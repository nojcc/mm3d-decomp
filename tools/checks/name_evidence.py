#!/usr/bin/env python3
"""name_evidence.py: a matched function's name taken from a counterpart needs independent evidence when its
code shape is ambiguous (CONTRIBUTING section 5).

A match proves the code at an address, not which zeldaret function it is. The shape is the code with what a struct
layout or an address changes left out (tools/near_match.py's norm()). A name is **ambiguous** when two or more
compiled zeldaret/mm or zeldaret/oot3d functions have the matched function's shape, or the game has two or more
functions of that shape. An ambiguous name needs one of:

  1. data-table   its address is a slot of a data table a C file of this unit places (its bytes are checked, so
                  the table is itself named with evidence), or in the literal pool of a placed function of the unit
  2. caller       a placed C function calls it (the image's md5 checks the call, and the caller's C names it)
  3. callees      it calls a function with at most 20 callers that the counterpart also calls, and that function is
                  placed and its own name trusted (a name in symbols/functions.csv alone is an unchecked claim)
  4. assert       it loads a location string naming its file (config/us/source_attribution.csv)

An address neighbour that is a match from the same file is not enough alone (27% of candidates next to a match
come from its file, 0.48% by chance), and with any of 1-4 it adds nothing, so it is not counted.

Names that are FUN_<address> make no claim, nor does armcc's name for a unit's static constructor
(`__sti___<file>`): compile.py places it only where the game's .init_array word points. A renamed function keeps its counterpart in the `candidate` and
`candidate_evidence` columns of symbols/functions.csv, so the name can be restored when evidence turns up.

Needs the build (build/us/code.ld), your code.bin and the compiled counterparts of tools/candidates.py compile
(build/candidates/obj); without them it skips.

    python3 tools/checks/name_evidence.py            check: fail on an ambiguous name without evidence
    python3 tools/checks/name_evidence.py --list     every ambiguous matched name and its evidence

Exit codes: 0 pass, 1 fail, 77 an input is absent.
"""

import argparse
import collections
import csv
import glob
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import near_match  # noqa: E402
from elf import Elf  # noqa: E402

BASE = 0x100000
AUTO = re.compile(r"^FUN_[0-9a-f]{8}$")
PIECE = re.compile(r"^\s*\.c_([0-9a-f]{8}) 0x[0-9a-f]{8} : \{ (\S+)\((\S+)\) \}$")
SPECIFIC_CALLERS = 20


def load_build():
    """(functions {address: unit}, data pieces [(address, end, unit)]) from build/us/code.ld."""
    funcs, data = {}, []
    sizes = {}
    for line in open(os.path.join(ROOT, "build", "us", "code.ld")):
        m = PIECE.match(line)
        if not m:
            continue
        addr, obj, sec = int(m.group(1), 16), m.group(2), m.group(3)
        unit = re.sub(r"^(?:obj|link)/|\.o$", "", obj)
        if sec.startswith("i."):
            funcs[addr] = unit
        else:
            data.append((addr, obj, sec, unit))
    for addr, obj, sec, unit in data:
        e = Elf.load(os.path.join(ROOT, "build", "us", obj))
        size = next(s["size"] for s in e.sections if s["name"] == sec)
        sizes[(addr, unit)] = size
    return funcs, [(a, a + sizes[(a, u)], u) for a, _o, _s, u in data]


def counterparts():
    """shape -> {(name, object)}, and name -> {symbols it refers to} for every compiled counterpart."""
    shapes = collections.defaultdict(set)
    refs = collections.defaultdict(set)
    for p in glob.glob(os.path.join(ROOT, "build", "candidates", "obj", "**", "*.o"), recursive=True):
        try:
            fs = near_match.compiled_functions(p, 4)
            e = Elf.load(p)
        except Exception:
            continue
        for name, _raw, words, _masked in fs:
            shapes[tuple(words)].add(name)
        syms = list(e.symbols())
        for s in e.sections:
            if s["name"].startswith("i."):
                for _o, _t, k in e.relocations().get(s["index"], []):
                    if syms[k]["name"]:
                        refs[s["name"][2:]].add(syms[k]["name"])
    return shapes, refs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--list", action="store_true", help="list every ambiguous matched name and its evidence")
    args = ap.parse_args()
    need = [
        os.path.join(ROOT, "build", "us", "code.ld"),
        os.path.join(ROOT, "orig", "us", "code.bin"),
        os.path.join(ROOT, "build", "candidates", "obj"),
    ]
    missing = [os.path.relpath(p, ROOT) for p in need if not os.path.exists(p)]
    if missing:
        print("name_evidence: skipped, no %s" % ", ".join(missing))
        return 77
    img = open(need[1], "rb").read()
    table = []
    with open(os.path.join(ROOT, "config", "us", "functions.csv")) as f:
        for r in csv.DictReader(f):
            table.append((int(r["address"], 16), int(r["size"]), int(r["code"]), r["thumb"] == "1"))
    by_addr = {a: (s, c, t) for a, s, c, t in table}
    with open(os.path.join(ROOT, "symbols", "functions.csv")) as f:
        names = {int(r["vaddr"], 16): r["name"] for r in csv.DictReader(f)}
    placed, data = load_build()
    shapes, refs = counterparts()

    def shape(a):
        c = by_addr[a][1]
        return tuple(near_match.norm(w) for w in struct.unpack_from("<%dI" % (c // 4), img, a - BASE))

    game_shapes = collections.Counter(shape(a) for a, s, c, t in table if not t and c >= 4)
    callers = collections.defaultdict(set)
    calls = collections.defaultdict(set)
    for a, s, c, t in table:
        if t:
            continue
        for i in range(0, c, 4):
            w = struct.unpack_from("<I", img, a - BASE + i)[0]
            # BL, or a B out of the function to another function's start (a tail call)
            if (w >> 25) & 7 == 5 and (w >> 28) != 0xF:
                off = w & 0xFFFFFF
                off -= (1 << 24) if off & 0x800000 else 0
                tgt = a + i + 8 + off * 4
                if not (w >> 24) & 1 and (a <= tgt < a + s or tgt not in by_addr):
                    continue
                callers[tgt].add(a)
                calls[a].add(tgt)
    located = collections.defaultdict(set)
    with open(os.path.join(ROOT, "config", "us", "source_attribution.csv")) as f:
        for r in csv.DictReader(f):
            located[int(r["function"], 16)].add(r["file"])

    def words(lo, hi):
        return [w & ~1 for w in struct.unpack_from("<%dI" % ((hi - lo) // 4), img, lo - BASE)]

    # what each placed data piece and each placed function's body (its literal pools included: the code column
    # counts them) holds, by unit
    table_slots = [(unit, lo, set(words(lo, hi - (hi - lo) % 4))) for lo, hi, unit in data]
    body = {p: set(words(p, p + by_addr[p][0])) for p in placed}

    cand = {}
    for a, unit in sorted(placed.items()):
        name = names.get(a, "FUN_%08x" % a)
        if AUTO.match(name) or name.startswith("__sti___"):
            continue
        sh = shape(a)
        cp, game = len(shapes.get(sh, set())), game_shapes[sh]
        if cp >= 2 or game >= 2:
            cand[a] = (name, unit, cp, game)
    # a source of evidence (a caller, the function whose pool holds the address, a table) is itself a claim: it
    # counts only when its own name is trusted, i.e. unambiguous or evidenced. Grow the trusted set to a fixpoint.
    trusted = {a for a in placed if a not in cand and not AUTO.match(names.get(a, "FUN_%08x" % a))}

    def evidence(a):
        name, unit, _cp, _game = cand[a]
        ev = []
        for u, lo, held in table_slots:
            others = (held & trusted) - {a}
            if u == unit and a in held and others:
                ev.append("data-table at %08x (also holds %s)" % (lo, names[min(others)]))
                break
        pool = sorted(names[p] for p in trusted if p != a and placed[p] == unit and a in body[p])
        if pool:
            ev.append("literal pool of " + ", ".join(pool[:3]))
        mc = sorted(names[c] for c in callers[a] if c in trusted)
        if mc:
            ev.append("caller: " + ", ".join(mc[:3]))
        shared = sorted(
            names[t]
            for t in calls[a]
            if t in names and t in trusted and len(callers[t]) <= SPECIFIC_CALLERS and names[t] in refs.get(name, ())
        )
        if shared:
            ev.append("callees: " + ", ".join(shared))
        if located[a]:
            ev.append("assert: " + ", ".join(sorted(located[a])))
        return ev

    while True:
        grown = {a for a in cand if a not in trusted and evidence(a)}
        if not grown:
            break
        trusted |= grown
    rows = [(a, cand[a][0], cand[a][1], by_addr[a][1], cand[a][2], cand[a][3], evidence(a)) for a in sorted(cand)]
    bad = [r for r in rows if not r[6]]
    if args.list:
        for a, name, _unit, code, cp, game, ev in rows:
            print(
                "%08x %-46s %4d B  counterparts %-3d game copies %-3d %s"
                % (a, name, code, cp, game, "; ".join(ev) or "NO EVIDENCE")
            )
    for a, name, unit, _code, cp, game, _ev in bad:
        print(
            "  %08x %s (%s): ambiguous (%d counterparts, %d game copies) with no independent evidence"
            % (a, name, unit, cp, game),
            file=sys.stderr,
        )
    if bad:
        print("name_evidence: %d of %d ambiguous matched names have no independent evidence" % (len(bad), len(rows)))
        return 1
    print("name_evidence: all %d ambiguous matched names have independent evidence" % len(rows))
    return 0


if __name__ == "__main__":
    sys.exit(main())
