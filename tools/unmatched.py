#!/usr/bin/env python3
"""unmatched.py: every function the build does not place, and the file that holds its C if it has any.

    python3 tools/unmatched.py          # write config/us/unmatched.csv
    python3 tools/unmatched.py --check  # is it current?

config/us/unmatched.csv is the counterpart of config/us/matched.csv (tools/checks/matched_kept.py): address, name and
unit for each function of config/us/functions.csv that is not placed. The unit is the source file whose NON_MATCHING C
the build compiled for it (the `.x_` pieces of build/us/code.ld), and is empty when no file has C for it yet. The
project site (tools/site/) reads it. tools/progress.sh rewrites it.

Exit codes: 0 pass, 1 stale, 77 no build/us/code.ld.
"""

import csv
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "checks"))
import matched_kept  # noqa: E402

LIST = os.path.join(ROOT, "config", "us", "unmatched.csv")
FUNCTIONS = os.path.join(ROOT, "config", "us", "functions.csv")
PIECE = re.compile(r"^\s*\.x_([0-9a-f]{8}) 0x[0-9a-f]{8} \(NOLOAD\) : \{ (?:obj|link)/(\S+)\.o\(i\.\S+\) \}$")


def context_units(lines):
    """{address: unit} for every NON_MATCHING function in a link script; the first file named, if two have C for it."""
    out = {}
    for line in lines:
        m = PIECE.match(line)
        if m:
            out.setdefault(int(m.group(1), 16), m.group(2))
    return out


def render(addresses, placed, names, units):
    rows = ["address,name,unit"]
    for a in sorted(set(addresses) - set(placed)):
        rows.append("%08x,%s,%s" % (a, names.get(a) or "FUN_%08x" % a, units.get(a, "")))
    return "\n".join(rows) + "\n"


def main(argv):
    if not os.path.exists(matched_kept.LD):
        print("unmatched: no build/us/code.ld; run tools/progress.sh first")
        return 77
    with open(FUNCTIONS) as f:
        addresses = [int(r["address"], 16) for r in csv.DictReader(f) if r["kind"] == "func"]
    with open(matched_kept.LD) as f:
        units = context_units(f)
    text = render(addresses, matched_kept.placed(), matched_kept.names(), units)
    old = None
    if os.path.exists(LIST):
        with open(LIST) as f:
            old = f.read()
    if "--check" in argv:
        if text != old:
            print("unmatched: config/us/unmatched.csv is stale; run python3 tools/unmatched.py")
            return 1
    elif text != old:
        with open(LIST, "w") as f:
            f.write(text)
    rows = text.splitlines()[1:]
    print("unmatched: %d functions not placed, %d of them with C" % (len(rows), sum(not r.endswith(",") for r in rows)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
