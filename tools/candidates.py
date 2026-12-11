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

  blocked    "compiler: " and the patterns tools/float_copies.py finds in the MM3D function (struct-vfp,
             int-vfp, and core-copy alongside them): register-class choices armcc 5.04 b82 never makes, so
             the function cannot match (docs/compiler.md, "Pure float copies"); "CopyF32: core-copy" when
             core-copy is the only one, which does not block (the copies are written with CopyF32,
             CONTRIBUTING section 6); empty otherwise

  imms       how many of the immediates of MOV, MVN, CMP, CMN and the logical operations agree, of
             the larger side's count: the constants the instruction shape drops
  placed     the counterpart is already placed at another MM3D address (a match under its name)
  fits       another unmatched game function fits the counterpart better (its address)

A counterpart counts as found when the name agrees, or the ratio is at least FOUND_RATIO, or
it is at least WEAK_RATIO with two more agreeing calls, constants or the file. Three things undo
a find that is neither exact nor by name: fewer than half the immediates agreeing below a ratio
of IMM_RATIO with at most one agreeing call; a counterpart already placed elsewhere below
PLACED_RATIO; and another unmatched game function fitting the same counterpart better (a counterpart
is one function; `fits`). Over every run's attempts before the first two were added, they undid 15 of
the 38 pairings a skip later called mislabeled (another function, or another copy) and 7 of the 278
that matched. Over runs 1 to 14, the third undid 22 of the 66 wrong pairings the first two let
through, and 15 of the 1,090 pairings that matched, scored as they stood before the match. The shape alone (immediates and offsets masked) says little about a short
function; two agreeing calls say more than its constants, which MM3D changes (its frame counts). The list is
ranked: blocked rows last; above them, rows already tried (a near miss, then a skip, gate or block as the
function's last logged outcome) below every untried row; then found first, exact before the rest, then by expected
bytes per attempt, the function's size times its size band's match rate (band_rates: every run's attempts in
config/us/match_attempts.csv, each function by its last outcome, recomputed at every rank), then by ratio. The
`attempt` column gives the last logged outcome (run, outcome, words off). Nothing from the game goes in
the CSV: addresses, sizes, names and scores only.

Reads: tools_cache/mm (a zeldaret/mm checkout, git clone https://github.com/zeldaret/mm),
tools_cache/oot3d, orig/us/code.bin, config/us/functions.csv, progress_categories.csv,
source_attribution.csv, symbols/functions.csv, progress/report.json.

Usage:
  tools/docker-build.sh python3 tools/candidates.py compile [-j N]
  python3 tools/candidates.py rank
  python3 tools/candidates.py show ADDRESS        the pairing and the counterpart's source
  python3 tools/candidates.py diff COMMIT [-v]    pairings found or not, and counterparts, against COMMIT's list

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
IMM_RATIO = 0.95
PLACED_RATIO = 0.90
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


IMM_OPS = {0x0: "and", 0x8: "tst", 0x9: "teq", 0xA: "cmp", 0xB: "cmp", 0xC: "orr", 0xD: "mov", 0xE: "bic", 0xF: "mvn"}


def immediates(words):
    """The immediates of a function's MOV, MVN, CMP, CMN, AND, ORR, BIC, TST and TEQ: the constants
    near_match.norm drops with the offsets. ADD and SUB are left out, their immediates being
    offsets as often as constants. A struct layout does not change these."""
    out = collections.Counter()
    for w in words:
        op = (w >> 21) & 0xF
        if (w >> 26) & 3 == 0 and (w >> 25) & 1 and op in IMM_OPS:
            rot, v = ((w >> 8) & 0xF) * 2, w & 0xFF
            out[(IMM_OPS[op], ((v >> rot) | (v << (32 - rot))) & 0xFFFFFFFF)] += 1
    return out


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


BAND_ORDER = ["<64", "64-256", "256-1K", "1K-4K", ">4K"]
PRIOR_WEIGHT = 2


def band_rates(sizes):
    """{band label: (rate, matches, attempts)} from config/us/match_attempts.csv: each function's last
    outcome, by the size band of its code. A band's rate is drawn toward the rate of the band below
    it by PRIOR_WEIGHT attempts' worth, so a band little tried is neither 0 nor 1 on one result."""
    last = {}
    path = os.path.join(ROOT, "config", "us", "match_attempts.csv")
    with open(path) as f:
        for r in csv.DictReader(f):
            last[int(r["address"], 16)] = r["outcome"]
    n, m = collections.Counter(), collections.Counter()
    for a, o in last.items():
        if a in sizes:
            label = band(sizes[a])[1]
            n[label] += 1
            m[label] += o == "match"
    out, prior = {}, None
    for label in BAND_ORDER:
        if prior is None:
            rate = m[label] / n[label] if n[label] else 0.5
        else:
            rate = (m[label] + PRIOR_WEIGHT * prior) / (n[label] + PRIOR_WEIGHT)
        out[label] = (rate, m[label], n[label])
        prior = rate
    return out


BLOCKING = ("struct-vfp", "int-vfp")


def blocked_label(found):
    """The blocked column: the patterns when one of them blocks, else the core-copy note, else empty."""
    if any(k in found for k in BLOCKING):
        return "compiler: " + " ".join(p for p in float_copies.PATTERNS if p in found)
    return "CopyF32: core-copy" if "core-copy" in found else ""


TRIED_ORDER = {"near_miss": 1, "skipped": 2, "gate": 2, "blocked": 2}


def last_attempts():
    """{address: (run, outcome, words off)}: each function's last row in config/us/match_attempts.csv."""
    out = {}
    with open(os.path.join(ROOT, "config", "us", "match_attempts.csv")) as f:
        for r in csv.DictReader(f):
            out[int(r["address"], 16)] = (r["run"], r["outcome"], r["words_off"])
    return out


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
            size=4 * n,
            words=[near_match.norm(w) for w in raw[:n]],
            imms=immediates(raw[:n]),
            consts=consts,
            callees=callees,
            name=names.get(a),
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
    placed = matched_names()
    patterns = float_copies.blocked_functions(code, [(a, g["size"]) for a, g in funcs.items()])
    # core-copy is written with CopyF32 (CONTRIBUTING section 6); only struct-vfp and int-vfp block a function
    blocked = {a: p for a, p in patterns.items() if any(k in p for k in BLOCKING)}
    index = collections.defaultdict(list)
    for a, g in funcs.items():
        g["sh"] = shingles(g["words"])
        for s in g["sh"]:
            index[s].append(a)
    index = {s: v for s, v in index.items() if len(v) <= MAX_DF}
    best = {}
    owner = {}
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
                ci = immediates(raw[: size // 4])
                ev["imms"] = (sum((ci & g["imms"]).values()), max(sum(ci.values()), sum(g["imms"].values())))
                ev["placed"] = name in placed
                extra = len(ev["calls"]) + min(ev["consts"], 3) + 2 * ev["file"]
                found = ev["exact"] or ev["name"] or r >= FOUND_RATIO or (r >= WEAK_RATIO and extra >= 2)
                if not (ev["exact"] or ev["name"]) and (
                    (ev["imms"][1] and 2 * ev["imms"][0] < ev["imms"][1] and r < IMM_RATIO and len(ev["calls"]) < 2)
                    or (ev["placed"] and r < PLACED_RATIO)
                ):
                    found = False
                score = (found, ev["exact"], r + 0.03 * extra)
                key = (project, rel, name)
                if key not in owner or score[2] > owner[key][0]:
                    owner[key] = (score[2], a)
                if a not in best or score > best[a][0]:
                    best[a] = (score, project, rel, name, size, ev)
    # One counterpart, one function: a find neither exact nor by name is undone when another unmatched game
    # function fits the same counterpart better.
    for a, ((found, exact, sc), project, rel, name, size, ev) in list(best.items()):
        other = owner[(project, rel, name)][1]
        ev["fits"] = other if other != a else None
        if found and other != a and not (exact or ev["name"]):
            best[a] = ((False, exact, sc), project, rel, name, size, ev)
    import callgraph

    rates = band_rates({r["address"]: r["code"] for r in callgraph.load_table()})
    rows = []
    for a, g in funcs.items():
        label = band(g["size"])[1]
        b = -rates[label][0] * g["size"]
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
            if ev["imms"][1]:
                evid.append("immediates %d of %d" % ev["imms"])
            if ev["placed"]:
                evid.append("counterpart placed elsewhere")
            if ev["fits"]:
                evid.append("counterpart fits %08x better" % ev["fits"])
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
    tried = last_attempts()

    def level(a):
        return TRIED_ORDER.get(tried[a][1], 0) if a in tried else 0

    rows.sort(key=lambda r: (r[0], level(r[5])) + r[1:6])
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
                "attempt",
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
                    blocked_label(patterns.get(a, {})),
                    " ".join(x for x in ("run " + tried[a][0],) + tried[a][1:] if x) if a in tried else "",
                ]
            )
    top = collections.Counter(r[7] for r in rows[:50])
    print(
        "candidates: top 50 by band: %s; %d bytes"
        % (
            ", ".join("%s %d" % (label, top[label]) for label in BAND_ORDER if top[label]),
            sum(r[6]["size"] for r in rows[:50]),
        )
    )
    lv = collections.Counter(level(r[5]) for r in rows if not r[0] and r[-1])
    print(
        "candidates: found and not blocked: %d untried, %d near misses, %d skipped (gate, block) ranked below them"
        % (lv[0], lv[1], lv[2])
    )
    nfound = sum(1 for r in rows if r[-1])
    nexact = sum(1 for r in rows if not r[2])
    by_band = collections.Counter(r[7] for r in rows if r[-1])
    nblk = [r for r in rows if r[0]]
    for label in BAND_ORDER:
        rate, m, n = rates[label]
        print("candidates: band %-6s %3d of %3d attempted functions matched; rate %.2f" % (label, m, n, rate))
    for p in BLOCKING + (None,):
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
    cc = [a for a, q in patterns.items() if "core-copy" in q]
    print(
        "candidates: core-copy  %4d unmatched game functions, %7d bytes (CopyF32; not blocking); %d rows with a found "
        "counterpart" % (len(cc), sum(funcs[a]["size"] for a in cc), sum(1 for r in rows if r[-1] and r[5] in cc))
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


def cmd_diff(args):
    """How the pairings of config/us/candidates.csv differ from its version at a commit, over the
    addresses both list: found to not found and back, and a different counterpart."""
    old = {
        r["address"]: r
        for r in csv.DictReader(
            subprocess.run(
                ["git", "show", "%s:config/us/candidates.csv" % args.commit],
                cwd=ROOT,
                capture_output=True,
                text=True,
                check=True,
            ).stdout.splitlines()
        )
    }
    with open(CSV_OUT) as f:
        new = {r["address"]: r for r in csv.DictReader(f)}
    both = [a for a in new if a in old]
    dropped = [a for a in both if old[a]["found"] == "1" and new[a]["found"] == "0"]
    gained = [a for a in both if old[a]["found"] == "0" and new[a]["found"] == "1"]
    changed = [
        a
        for a in both
        if new[a]["found"] == "1"
        and old[a]["found"] == "1"
        and (old[a]["project"], old[a]["file"], old[a]["counterpart"])
        != (new[a]["project"], new[a]["file"], new[a]["counterpart"])
    ]
    for label, sel in (
        ("found, now not found", dropped),
        ("not found, now found", gained),
        ("found, another counterpart", changed),
    ):
        print(
            "candidates diff %s: %-28s %4d rows, %7d bytes"
            % (args.commit, label, len(sel), sum(int(new[a]["size"]) for a in sel))
        )
        if args.verbose:
            for a in sel:
                print(
                    "  %s %5s %-40s %s"
                    % (a, new[a]["size"], new[a]["counterpart"] or old[a]["counterpart"], new[a]["evidence"])
                )
    print(
        "candidates diff %s: found %d, now %d (%d addresses in both lists, %d only at %s, %d only now)"
        % (
            args.commit,
            sum(r["found"] == "1" for r in old.values()),
            sum(r["found"] == "1" for r in new.values()),
            len(both),
            len(old) - len(both),
            args.commit,
            len(new) - len(both),
        )
    )
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("compile")
    c.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4)
    sub.add_parser("rank")
    s = sub.add_parser("show")
    s.add_argument("address")
    d = sub.add_parser("diff")
    d.add_argument("commit")
    d.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    return dict(compile=cmd_compile, rank=cmd_rank, show=cmd_show, diff=cmd_diff)[args.cmd](args)


if __name__ == "__main__":
    sys.exit(main())
