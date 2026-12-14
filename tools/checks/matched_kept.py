#!/usr/bin/env python3
"""matched_kept.py: no function that was matched is lost.

config/us/matched.csv lists every C function the build places, by address, with its name and the
source file that placed it. It is regenerated at each commit (the pre-commit hook), so it is the
list of functions matched at the last commit. This check compares the latest build's placed
functions (the `.c_` function pieces of build/us/code.ld, which compile.py and tools/progress.sh
write) with that list, and fails if any listed address is no longer placed. It names each one and
the file it was in, so a function deleted by mistake, or made static and no longer emitted, is
found right away. It needs no git, so it can run in the middle of a matching run:

    python3 tools/checks/matched_kept.py               compare the build with config/us/matched.csv
    python3 tools/checks/matched_kept.py --base FILE   compare with another list (the hook uses HEAD's)
    python3 tools/checks/matched_kept.py --write       rewrite config/us/matched.csv from the build,
                                                       only if nothing listed is lost
    python3 tools/checks/matched_kept.py --allow-lost 0x1A2B3C,...   accept these losses (a function
                                                       removed on purpose; say why in the commit)
    python3 tools/checks/matched_kept.py --count       check only that the list has as many functions
                                                       as the committed report (needs no build; CI)

Run tools/progress.sh (or compile.py) first: the check reads the build, not the source.

Exit codes: 0 pass, 1 a listed function is lost or the list is out of step, 77 no build/us/code.ld.
"""

import argparse
import csv
import io
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LIST = os.path.join(ROOT, "config", "us", "matched.csv")
LD = os.path.join(ROOT, "build", "us", "code.ld")
PIECE = re.compile(r"^\s*\.c_([0-9a-f]{8}) 0x[0-9a-f]{8} : \{ obj/(\S+)\.o\(i\.(\S+)\) \}$")
FIELDS = ["address", "name", "unit"]


def names():
    with open(os.path.join(ROOT, "symbols", "functions.csv")) as f:
        return {int(r["vaddr"], 16): r["name"] for r in csv.DictReader(f)}


def placed():
    """{address: (name, unit)} for every function piece of the latest build's link script."""
    known = names()
    out = {}
    for line in open(LD):
        m = PIECE.match(line)
        if m:
            a = int(m.group(1), 16)
            out[a] = (known.get(a) or m.group(3), m.group(2))
    return out


def read_list(text):
    return {int(r["address"], 16): (r["name"], r["unit"]) for r in csv.DictReader(io.StringIO(text))}


def write_list(rows):
    with open(LIST, "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(FIELDS)
        for a in sorted(rows):
            w.writerow(["%08x" % a, rows[a][0], rows[a][1]])


def count_only():
    report = json.load(open(os.path.join(ROOT, "progress", "report.json")))
    n = sum(len(u.get("functions", [])) for u in report["units"] if u["name"].startswith("src/"))
    listed = len(read_list(open(LIST).read()))
    if n != listed:
        print(
            "matched_kept: config/us/matched.csv lists %d functions; the committed report has %d C functions. "
            "Run tools/progress.sh, then python3 tools/checks/matched_kept.py --write, and commit both." % (listed, n)
        )
        return 1
    print("matched_kept: config/us/matched.csv lists the report's %d C functions" % n)
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--base", help="the list to compare with (default config/us/matched.csv)")
    ap.add_argument("--write", action="store_true", help="rewrite config/us/matched.csv from the build")
    ap.add_argument("--allow-lost", default="", help="comma-separated addresses whose loss is accepted")
    ap.add_argument("--count", action="store_true", help="only compare the list's size with the report")
    args = ap.parse_args()

    if args.count:
        return count_only()
    if not os.path.exists(LD):
        print("matched_kept: no build/us/code.ld; run tools/progress.sh first")
        return 77

    if args.base:
        base = read_list(open(args.base).read())
    elif os.path.exists(LIST):
        base = read_list(open(LIST).read())
    else:
        base = {}
    allowed = {int(a, 16) for a in args.allow_lost.replace(" ", "").split(",") if a}
    now = placed()

    lost = sorted(a for a in base if a not in now and a not in allowed)
    if lost:
        print("matched_kept: %d function(s) matched before are no longer placed:" % len(lost))
        for a in lost:
            name, unit = base[a]
            print("  %08x  %-40s  was in %s.cpp" % (a, name, unit))
        print(
            "Restore each one (a deleted or overwritten function, a file reused for another function, or a\n"
            "function made static that nothing calls). Rebuild with tools/progress.sh, then run this again."
        )
        return 1

    gained = len([a for a in now if a not in base])
    if args.write:
        write_list(now)
        print("matched_kept: wrote config/us/matched.csv, %d functions (%d new)" % (len(now), gained))
        return 0
    print("matched_kept: all %d listed functions are still placed; %d new" % (len(base), gained))
    return 0


if __name__ == "__main__":
    sys.exit(main())
