#!/usr/bin/env python3
"""code_progress.py: code progress counts placed C functions only.

The report's matched code must equal the code size (config/us/functions.csv's `code` column, the function
without its literal pool) of exactly the C functions compile.py placed (the `.c_` function pieces of
build/us/code.ld). So no byte of the original image (base.s) and no NON_MATCHING context function (linked
NOLOAD, never placed) can count, and neither can C data: data is not part of the code figure.

Exit codes: 0 pass, 1 fail, 77 no build/us/code.ld or no report.
"""

import csv
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PIECE = re.compile(r"^\s*\.c_([0-9a-f]{8}) 0x[0-9a-f]{8} : \{ \S+\(i\.\S+\) \}$")


def main():
    ld = os.path.join(ROOT, "build", "us", "code.ld")
    report = os.path.join(ROOT, "progress", "report.json")
    if not (os.path.exists(ld) and os.path.exists(report)):
        print("code_progress: no build/us/code.ld or progress/report.json")
        return 77
    with open(os.path.join(ROOT, "config", "us", "functions.csv")) as f:
        code = {int(r["address"], 16): int(r["code"]) for r in csv.DictReader(f)}
    placed = [int(m.group(1), 16) for m in map(PIECE.match, open(ld)) if m]
    want = sum(code[a] for a in placed)
    got = int(json.load(open(report))["measures"]["matched_code"])
    if got != want:
        print(
            "code_progress: the report counts %d matched code bytes; the %d placed C functions have %d"
            % (got, len(placed), want)
        )
        return 1
    print("code_progress: %d matched code bytes, all from the %d placed C functions" % (got, len(placed)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
