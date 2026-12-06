#!/usr/bin/env python3
"""placed_match.py: every C function the build places must score 100% in objdiff.

compile.py's md5 check covers the whole image, so a C function that is shorter than the
piece it replaces passes it whenever the bytes it leaves out happen to be the original's
(they come from base.o). objdiff sees the difference: it compares each function with its
original, sized like armcc's symbol. This fails if any function in a src/ unit of the
committed progress/report.json scores below 100%. compile.py checks the other half at build
time: each placed function fills its piece of config/us/functions.csv exactly and its bytes
are the original's.

Exit codes: 0 pass, 1 fail, 77 a tracked input is absent.
"""

import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def main():
    path = os.path.join(ROOT, "progress", "report.json")
    if not os.path.exists(path):
        print("placed_match: no progress/report.json")
        return 77
    report = json.load(open(path))
    n, low = 0, []
    for unit in report["units"]:
        if not unit["name"].startswith("src/"):
            continue
        for f in unit.get("functions", []):
            n += 1
            pct = f.get("fuzzy_match_percent", 0.0)
            if pct < 100.0:
                low.append("%s %s %.2f%%" % (unit["name"], f["name"], pct))
    if low:
        for line in low:
            print("  below 100%%: %s" % line, file=sys.stderr)
        print("placed_match: %d of %d C functions score below 100%% in objdiff" % (len(low), n))
        return 1
    print("placed_match: all %d C functions score 100%% in objdiff" % n)
    return 0


if __name__ == "__main__":
    sys.exit(main())
