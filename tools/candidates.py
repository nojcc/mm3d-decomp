#!/usr/bin/env python3
"""candidates.py: which unmatched game functions have a counterpart in zeldaret/mm or zeldaret/oot3d.

The matching work list: which unmatched functions to port next, from what. Two steps:

  compile   compile every C file of zeldaret/mm (src/code, src/overlays) and every C++ file of
            zeldaret/oot3d (src/game) with MM3D's compiler and flags (compile.py), in the build
            image. mm's own headers are used as they are; a header the N64 build generates from
            the ROM (asset and message tables) is an empty stub, and an identifier it would have
            declared is declared as an array (or, in capitals, a constant) in a per-file
            preinclude, until the file compiles or the errors are something else.
  rank      compare each compiled function with every unmatched `game`-category ARM function
            of MM3D (config/us/progress_categories.csv) and write config/us/candidates.csv.

The comparison is tools/near_match.py's: instructions without their offsets, immediates and
branch targets, so the same C over a different struct layout still scores high. Shingles of
four such words narrow the search, then difflib's ratio scores the closest. The evidence for a
pairing, each column of the CSV:

  ratio      the instruction-shape score (1.0: the same instructions in the same order)
  exact      the compiled bytes, code and literal pool, are the game's, relocated words aside:
             the C compiles to MM3D's function once its callees and globals are named
  name       the MM3D function already has this name in symbols/functions.csv
  calls      named functions both call (MM3D's callees named in symbols/functions.csv)
  consts     literal-pool constants both load (floats and words other than 0, 1 and -1)
  file       the MM3D function loads a location string naming a source file (Grezzo's
             z_xxx.cpp) whose stem the counterpart's file shares

  blocked    "compiler: " and the patterns tools/float_copies.py finds in the MM3D function (core-copy,
             struct-vfp, int-vfp): register-class choices armcc 5.04 b82 never makes, so the function
             cannot match (docs/compiler.md, "Pure float copies"); empty otherwise

A counterpart counts as found when the name agrees, or the ratio is at least FOUND_RATIO, or
it is at least WEAK_RATIO with two more agreeing calls, constants or the file. The list is
ranked: blocked rows last, then found first, exact before the rest, then the 256 B to 1 KB band (God Hand's best bytes per attempt), then 1 KB
to 4 KB, then 64 to 256 B, then the rest; by ratio within a band. Nothing from the game goes in
the CSV: addresses, sizes, names and scores only.

Reads: tools_cache/mm (a zeldaret/mm checkout, git clone https://github.com/zeldaret/mm),
tools_cache/oot3d, orig/us/code.bin, config/us/functions.csv, progress_categories.csv,
source_attribution.csv, symbols/functions.csv, progress/report.json.

Usage:
  tools/docker-build.sh python3 tools/candidates.py compile [-j N]
  python3 tools/candidates.py rank
  python3 tools/candidates.py show ADDRESS        the pairing and the counterpart's source

Exit codes: 0 done, 1 nothing compiled, 77 no code.bin, compiler or checkout.
"""

import argparse
import collections
import concurrent.futures
import csv
import difflib
import glob
import json
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import float_copies  # noqa: E402
import near_match  # noqa: E402
from elf import STT_FUNC, Elf  # noqa: E402

ROOT = os.path.dirname(HERE)
BASE = 0x100000
MM = os.path.join(ROOT, "tools_cache", "mm")
OOT3D = os.path.join(ROOT, "tools_cache", "oot3d")
OUT = os.path.join(ROOT, "build", "candidates")
CSV_OUT = os.path.join(ROOT, "config", "us", "candidates.csv")
ARMCC = os.path.join(ROOT, "tools_cache", "armcc", "5.04", "b82", "bin", "armcc.exe")
FOUND_RATIO = 0.70
WEAK_RATIO = 0.55
MIN_SIZE = 32
SHINGLE = 4
MAX_DF = 400


def cflags(cpp):
    sys.path.insert(0, ROOT)
    import compile as build  # noqa: E402

    flags = " ".join(build.CFLAGS).split()
    if not cpp:
        flags = [f for f in flags if f not in ("--cpp", "--force_new_nothrow")] + ["--c99", "--gnu"]
    return flags


MM_ARGS = [
    "-I%s" % os.path.join(MM, d) for d in ("include", "include/libc", "src", ".")
] + "-DNON_MATCHING -DAVOID_UB -D_LANGUAGE_C -DF3DEX_GBI_2 -DF3DEX_GBI_PL -DGBI_DOWHILE -DMM_VERSION=N64_US".split()
OOT3D_ARGS = ["-I%s" % os.path.join(OOT3D, d) for d in ("include", "src", ".")]


def sources():
    """[(project, path relative to the project, absolute path)]."""
    out = []
    for f in sorted(glob.glob(os.path.join(MM, "src", "code", "*.c"))):
        out.append(("mm", os.path.relpath(f, MM), f))
    for f in sorted(glob.glob(os.path.join(MM, "src", "overlays", "**", "*.c"), recursive=True)):
        out.append(("mm", os.path.relpath(f, MM), f))
    for f in sorted(glob.glob(os.path.join(OOT3D, "src", "game", "**", "*.cpp"), recursive=True)):
        out.append(("oot3d", os.path.relpath(f, OOT3D), f))
    return out


def obj_path(project, rel):
    return os.path.join(OUT, "obj", project, re.sub(r"\.(c|cpp)$", ".o", rel))


UNDEF = re.compile(r'identifier "(\w+)" is undefined')
MISSING = re.compile(r'cannot open source input file "([^"]+)"')


def compile_one(project, rel, path):
    """Compile one file, stubbing what the N64 build would generate. True if it compiled."""
    o = obj_path(project, rel)
    if os.path.exists(o):
        return True
    os.makedirs(os.path.dirname(o), exist_ok=True)
    pre = o[:-2] + ".pre.h"
    stubs = {}
    gen = os.path.join(OUT, "gen")
    args = ["wibo", ARMCC, "-c"] + cflags(project == "oot3d")
    args += (MM_ARGS if project == "mm" else OOT3D_ARGS) + ["-I%s" % gen, "--preinclude=%s" % pre]
    for _ in range(6):
        with open(pre, "w") as f:
            for name, kind in sorted(stubs.items()):
                f.write("#define %s 1\n" % name if kind == "const" else "extern unsigned char %s[];\n" % name)
        p = subprocess.run(args + [path, "-o", o], capture_output=True, text=True)
        log = p.stdout + p.stderr
        if p.returncode == 0 and os.path.exists(o):
            return True
        new = False
        for m in MISSING.findall(log):
            stub = os.path.join(gen, m)
            if not os.path.exists(stub):
                os.makedirs(os.path.dirname(stub), exist_ok=True)
                open(stub, "w").close()
                new = True
        for m in UNDEF.findall(log):
            if m not in stubs:
                stubs[m] = "const" if m.isupper() or m.endswith("_MAX") else "array"
                new = True
        if not new:
            break
    with open(o + ".log", "w") as f:
        f.write(log)
    return False


def cmd_compile(args):
    if not os.path.exists(ARMCC) or not os.path.isdir(MM):
        print("candidates: needs tools_cache/armcc (tools/setup_toolchain.sh) and tools_cache/mm (a zeldaret/mm clone)")
        return 77
    srcs = sources()
    ok = collections.Counter()
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as ex:
        for (project, _rel, _p), done in zip(srcs, ex.map(lambda s: compile_one(*s), srcs)):
            ok[(project, done)] += 1
    for project in ("mm", "oot3d"):
        print(
            "candidates: %s: %d of %d files compiled"
            % (project, ok[(project, True)], ok[(project, True)] + ok[(project, False)])
        )
    return 0 if ok[("mm", True)] else 1


# ---- rank


def compiled(project, rel):
    """[(name, size, raw, words, masked, consts, callees)] for each ARM function in the object."""
    o = obj_path(project, rel)
    if not os.path.exists(o):
        return []
    e = Elf.load(o)
    relocs = e.reloc_offsets()
    syms = list(e.symbols())
    calls = {}
    for sec, rs in e.relocations().items():
        for off, typ, idx in rs:
            if typ in (28, 29, 1) and idx < len(syms) and syms[idx]["name"]:  # CALL, JUMP24, ABS32
                calls[(sec, off)] = syms[idx]["name"]
    per_section = collections.Counter(s["shndx"] for s in syms if s["type"] == STT_FUNC)
    out = []
    for s in syms:
        if s["type"] != STT_FUNC or s["shndx"] in (0, 0xFFF1, 0xFFF2) or s["value"] & 1 or s["size"] < MIN_SIZE:
            continue
        data = e.data(s["shndx"])
        start, n = s["value"], s["size"] // 4
        total = len(data) // 4 if per_section[s["shndx"]] == 1 and start == 0 else n
        raw = list(struct.unpack_from("<%dI" % total, data, start))
        masked = {(o_ - start) // 4 for o_ in relocs.get(s["shndx"], ()) if start <= o_ < start + 4 * total}
        consts = {w for i, w in enumerate(raw[n:], n) if i not in masked and w not in (0, 1, 0xFFFFFFFF)}
        callees = {
            near_match.plain_name(t)
            for (sec, off), t in calls.items()
            if sec == s["shndx"] and start <= off < start + 4 * n
        }
        out.append(
            (
                near_match.plain_name(s["name"]),
                4 * n,
                raw,
                [near_match.norm(w) for w in raw[:n]],
                masked,
                consts,
                callees,
            )
        )
    return out


def is_exact(code, a, raw, masked):
    """The compiled words, code and literal pool, equal the game's at a, relocated words aside."""
    got = struct.unpack_from("<%dI" % len(raw), code, a - BASE)
    for i, (x, y) in enumerate(zip(raw, got)):
        if i in masked:
            if ((x >> 25) & 7) == 5 and near_match.norm(x) != near_match.norm(y):
                return False
        elif x != y:
            return False
    return True


def shingles(words):
    return {tuple(words[i : i + SHINGLE]) for i in range(len(words) - SHINGLE + 1)}


def band(size):
    if 256 <= size <= 1024:
        return 0, "256-1K"
    if 1024 < size <= 4096:
        return 1, "1K-4K"
    if 64 <= size < 256:
        return 2, "64-256"
    return 3, ">4K" if size > 4096 else "<64"


def matched_names():
    with open(os.path.join(ROOT, "progress", "report.json")) as f:
        rep = json.load(f)
    out = set()
    for u in rep["units"]:
        if u["name"].startswith("src/"):
            out |= {near_match.plain_name(fn["name"]) for fn in u.get("functions", ())}
    return out


def game_side(code):
    import callgraph
    import progress_categories

    import symbols

    table = callgraph.load_table()
    cats = progress_categories.load()
    names = {r["vaddr"]: r["name"] for r in symbols.load()}
    done = matched_names()
    funcs = {}
    for r in table:
        a = r["address"]
        if r["thumb"] or cats.get(a, "game") != "game" or r["code"] < MIN_SIZE or names.get(a) in done:
            continue
        n = r["code"] // 4
        raw = struct.unpack_from("<%dI" % (r["size"] // 4), code, a - BASE)
        pool = raw[n:]
        callees = set()
        for i in range(n):
            w = raw[i]
            if (w & 0x0F000000) == 0x0B000000:
                off = (w & 0xFFFFFF) << 2
                if off & 0x2000000:
                    off -= 0x4000000
                t = a + 4 * i + 8 + off
                if t in names:
                    callees.add(names[t])
        consts = {w for w in pool if w not in (0, 1, 0xFFFFFFFF) and not (BASE <= w < 0x800000)}
        funcs[a] = dict(
            size=4 * n, words=[near_match.norm(w) for w in raw[:n]], consts=consts, callees=callees, name=names.get(a)
        )
    files = collections.defaultdict(set)
    with open(os.path.join(ROOT, "config", "us", "source_attribution.csv")) as f:
        for r in csv.DictReader(f):
            files[int(r["function"], 16)].add(r["file"])
    return funcs, files


def stem(path):
    s = os.path.splitext(os.path.basename(path))[0]
    return s[2:] if s.startswith("z_") else s


def cmd_rank(args):
    cb = os.path.join(ROOT, "orig", "us", "code.bin")
    if not os.path.exists(cb):
        print("candidates: no orig/us/code.bin")
        return 77
    with open(cb, "rb") as f:
        code = f.read()
    funcs, files = game_side(code)
    blocked = float_copies.blocked_functions(code, [(a, g["size"]) for a, g in funcs.items()])
    index = collections.defaultdict(list)
    for a, g in funcs.items():
        g["sh"] = shingles(g["words"])
        for s in g["sh"]:
            index[s].append(a)
    index = {s: v for s, v in index.items() if len(v) <= MAX_DF}
    best = {}
    ncomp = 0
    for project, rel, _p in sources():
        for name, size, raw, words, masked, consts, callees in compiled(project, rel):
            ncomp += 1
            sh = shingles(words)
            hits = collections.Counter()
            for s in sh:
                for a in index.get(s, ()):
                    hits[a] += 1
            for a, h in hits.most_common(6):
                g = funcs[a]
                if not 0.6 <= g["size"] / size <= 1.6 or h < 2:
                    continue
                sm = difflib.SequenceMatcher(None, words, g["words"], autojunk=False)
                if sm.quick_ratio() < WEAK_RATIO:
                    continue
                r = sm.ratio()
                ev = dict(
                    ratio=r,
                    exact=g["size"] == size and is_exact(code, a, raw, masked),
                    name=g["name"] == name,
                    calls=sorted(callees & g["callees"]),
                    consts=len(consts & g["consts"]),
                    file=any(stem(f) == stem(rel) for f in files.get(a, ())),
                )
                extra = len(ev["calls"]) + min(ev["consts"], 3) + 2 * ev["file"]
                found = ev["exact"] or ev["name"] or r >= FOUND_RATIO or (r >= WEAK_RATIO and extra >= 2)
                score = (found, ev["exact"], r + 0.03 * extra)
                if a not in best or score > best[a][0]:
                    best[a] = (score, project, rel, name, size, ev)
    rows = []
    for a, g in funcs.items():
        b, label = band(g["size"])
        if a in best:
            (found, exact, sc), project, rel, name, size, ev = best[a]
            evid = ["exact" if exact else "ratio %.2f" % ev["ratio"]]
            if ev["name"]:
                evid.append("same name")
            if ev["calls"]:
                evid.append("calls " + " ".join(ev["calls"][:4]))
            if ev["consts"]:
                evid.append("%d shared constants" % ev["consts"])
            if ev["file"]:
                evid.append("location string names %s" % stem(rel))
            rows.append(
                (
                    a in blocked,
                    not found,
                    not exact,
                    b,
                    -sc,
                    a,
                    g,
                    label,
                    project,
                    rel,
                    name,
                    size,
                    "; ".join(evid),
                    found,
                )
            )
        elif g["name"] or a in files:
            rows.append((a in blocked, True, True, b, 0, a, g, label, "", "", "", 0, "", False))
    rows.sort(key=lambda r: r[:6])
    with open(CSV_OUT, "w") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(
            [
                "rank",
                "address",
                "size",
                "band",
                "name",
                "found",
                "project",
                "file",
                "counterpart",
                "counterpart_size",
                "evidence",
                "blocked",
            ]
        )
        for i, r in enumerate(rows, 1):
            blk, _nf, _ne, _b, _s, a, g, label, project, rel, name, size, evid, found = r
            w.writerow(
                [
                    i,
                    "%08x" % a,
                    g["size"],
                    label,
                    g["name"] or "",
                    int(found),
                    project,
                    rel,
                    name,
                    size or "",
                    evid,
                    "compiler: " + " ".join(p for p in float_copies.PATTERNS if p in blocked[a]) if blk else "",
                ]
            )
    nfound = sum(1 for r in rows if r[-1])
    nexact = sum(1 for r in rows if not r[2])
    by_band = collections.Counter(r[7] for r in rows if r[-1])
    nblk = [r for r in rows if r[0]]
    for p in float_copies.PATTERNS + (None,):
        sel = [r for r in nblk if p is None or p in blocked[r[5]]]
        allf = [a for a in blocked if p is None or p in blocked[a]]
        print(
            "candidates: %-10s %4d rows blocked, %7d bytes; %4d with a found counterpart, %7d bytes; "
            "%4d unmatched game functions, %7d bytes"
            % (
                p or "any",
                len(sel),
                sum(r[6]["size"] for r in sel),
                sum(1 for r in sel if r[-1]),
                sum(r[6]["size"] for r in sel if r[-1]),
                len(allf),
                sum(funcs[a]["size"] for a in allf),
            )
        )
    print(
        "candidates: blocked game code is %d of %d unmatched bytes (%.1f%%)"
        % (
            sum(funcs[a]["size"] for a in blocked),
            sum(g["size"] for g in funcs.values()),
            100.0 * sum(funcs[a]["size"] for a in blocked) / sum(g["size"] for g in funcs.values()),
        )
    )
    print("candidates: %d compiled functions compared with %d unmatched game functions" % (ncomp, len(funcs)))
    print(
        "candidates: %d counterparts found, %d exact (%s), %d rows in %s"
        % (
            nfound,
            nexact,
            ", ".join("%s %d" % kv for kv in sorted(by_band.items())),
            len(rows),
            os.path.relpath(CSV_OUT, ROOT),
        )
    )
    return 0


def cmd_show(args):
    a = int(args.address, 16)
    with open(CSV_OUT) as f:
        for r in csv.DictReader(f):
            if int(r["address"], 16) == a:
                print(r)
                base = MM if r["project"] == "mm" else OOT3D
                src = open(os.path.join(base, r["file"])).read()
                m = re.search(r"^[\w \*]+\b%s\(.*?^}" % re.escape(r["counterpart"]), src, re.S | re.M)
                print(m.group(0) if m else "(definition not found)")
                return 0
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("compile")
    c.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4)
    sub.add_parser("rank")
    s = sub.add_parser("show")
    s.add_argument("address")
    args = ap.parse_args()
    return dict(compile=cmd_compile, rank=cmd_rank, show=cmd_show)[args.cmd](args)


if __name__ == "__main__":
    sys.exit(main())
