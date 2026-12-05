#!/usr/bin/env python3
"""progress_categories.py: which functions are not the game's own code, for the progress report.

The report splits .text into three categories, the way God Hand's keeps CRI's middleware
apart, so the game's percentage counts only code Grezzo wrote:

  runtime   ARM's runtime library: the Thumb functions tools/runtime_library.py confirms
            (named, or reached only from the library); docs/runtime_library.md
  sdk       Nintendo's SDK, by a lower bound: ARM functions with a system call (svc) or a
            read of the thread-local-storage register (mrc p15, 0, rX, c13, c0, 3), which
            game code never does itself; docs/sdk.md
  game      everything else

Writes config/us/progress_categories.csv (address,category) with the runtime and sdk rows;
a function not listed is game. tools/targets.py reads it to put each unmatched function in
a unit of its category, and objdiff.json lists the three.

Reads: orig/us/code.bin (not committed), config/us/functions.csv,
config/us/runtime_library.csv.

Usage:
  python3 tools/progress_categories.py           regenerate the CSV
  python3 tools/progress_categories.py --check   exit 1 if the committed CSV differs

Exit codes: 0 done (or up to date), 1 --check found a difference, 77 no code.bin.
"""

import argparse
import csv
import io
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import arm_scan  # noqa: E402
import runtime_library  # noqa: E402

BASE = 0x100000
CODE = os.path.join(ROOT, "orig", "us", "code.bin")
OUT = os.path.join(ROOT, "config", "us", "progress_categories.csv")


def sdk_functions(code):
    """ARM functions whose code (not their literal pool) has an svc or reads the TLS register."""
    out = set()
    for r in runtime_library.load_table():
        if r["thumb"]:
            continue
        a, size = r["address"], r["size"]
        pool = arm_scan.pool_words(code, BASE, a, size)
        for k in range(size // 4):
            if k in pool:
                continue
            (w,) = struct.unpack_from("<I", code, a - BASE + 4 * k)
            if (w & 0xFF000000) == 0xEF000000 or (w & 0x0FFF0FFF) == 0x0E1D0F70:  # svc (AL); mrc TLS
                out.add(a)
                break
    return out


def render(code):
    rows = [(a, "runtime") for a in runtime_library.library_functions(code)]
    rows += [(a, "sdk") for a in sdk_functions(code)]
    rows.sort()
    buf = io.StringIO()
    w = csv.writer(buf, lineterminator="\n")
    w.writerow(["address", "category"])
    w.writerows(("%08x" % a, c) for a, c in rows)
    return buf.getvalue()


def load(path=OUT):
    """address -> category for every function not in `game` (missing file: none)."""
    if not os.path.exists(path):
        return {}
    with open(path) as f:
        return {int(r["address"], 16): r["category"] for r in csv.DictReader(f)}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true", help="compare with the committed CSV, write nothing")
    args = ap.parse_args()
    if not os.path.exists(CODE):
        print("progress_categories: no orig/us/code.bin; extract it with tools/extract_code.py")
        return 77
    with open(CODE, "rb") as f:
        code = f.read()
    new = render(code)
    old = open(OUT).read() if os.path.exists(OUT) else None
    rel = os.path.relpath(OUT, ROOT)
    if old == new:
        print("progress_categories: %s is current" % rel)
        return 0
    if args.check:
        print("progress_categories: %s is stale (python3 tools/progress_categories.py)" % rel)
        return 1
    with open(OUT, "w") as f:
        f.write(new)
    print("progress_categories: wrote %s" % rel)
    return 0


if __name__ == "__main__":
    sys.exit(main())
