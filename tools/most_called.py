#!/usr/bin/env python3
"""most_called.py: the untried game functions that the most other functions call.

A list of what to match next, from the bottom of the call graph up. A function called from
many places sits low in the call graph: it is usually small, its prototype is already pinned by
its matched callers, and when tried it matches far more often than the average function.

A function is listed when all of these hold:

  - it is an ARM `func` piece of config/us/functions.csv, in the `game` category
    (config/us/progress_categories.csv: not ARM's runtime library, not the SDK);
  - it is not matched (config/us/matched.csv) and has no row in config/us/match_attempts.csv;
  - its code is under 1 KB;
  - tools/float_copies.py finds no blocking pattern in it (struct-vfp, int-vfp: register-class
    choices armcc 5.04 b82 never makes; see tools/candidates.py's `blocked` column);
  - at least MIN_CALLERS distinct other functions call it, branch to it, or reach it through a
    veneer (tools/callgraph.py's references; pointers in code or data do not count).

Columns:
  rank         1 is the most called
  address      the function's address
  name         its name in symbols/functions.csv, if any
  callers      distinct functions that call it
  code         its code bytes, literal pool excluded
  counterpart  the found zeldaret/mm or oot3d counterpart in config/us/candidates.csv, if any
  file         that counterpart's source file

The list goes stale as functions are tried: regenerate it once new attempts are logged.

Reads: orig/us/code.bin (not committed), config/us/functions.csv, config/us/matched.csv,
config/us/match_attempts.csv, config/us/progress_categories.csv, config/us/candidates.csv,
symbols/functions.csv.

Usage:
  python3 tools/most_called.py           write config/us/most_called.csv
  python3 tools/most_called.py --check   exit 1 if the committed CSV differs from what it would write
  python3 tools/most_called.py --stats   print the list's size, by caller band

Exit codes: 0 done (or up to date), 1 --check found a difference, 77 no code.bin.
"""

import argparse
import csv
import io
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import callgraph  # noqa: E402
import float_copies  # noqa: E402
import progress_categories  # noqa: E402

import symbols  # noqa: E402

CODE = os.path.join(ROOT, "orig", "us", "code.bin")
CONFIG = os.path.join(ROOT, "config", "us")
OUT = os.path.join(CONFIG, "most_called.csv")

MIN_CALLERS = 10
MAX_CODE = 1024
BLOCKING = ("struct-vfp", "int-vfp")
DIRECT = ("call", "branch", "veneer")


def addresses(path, column="address"):
    with open(path) as f:
        return {int(r[column], 16) for r in csv.DictReader(f)}


def counterparts():
    """address -> (counterpart, file) for the best found row of config/us/candidates.csv."""
    out = {}
    with open(os.path.join(CONFIG, "candidates.csv")) as f:
        for r in csv.DictReader(f):
            a = int(r["address"], 16)
            if r["found"] == "1" and a not in out:
                out[a] = (r["counterpart"], r["file"])
    return out


def callers(refs):
    """address -> number of distinct other functions that reach it directly."""
    return {t: len({s for s, kind in src if kind in DIRECT and s != t}) for t, src in refs.items()}


def rows(code):
    table = [r for r in callgraph.load_table() if not r["thumb"]]
    refs, _data = callgraph.references(code, callgraph.load_table())
    fan = callers(refs)
    cats = progress_categories.load()
    done = addresses(os.path.join(CONFIG, "matched.csv")) | addresses(os.path.join(CONFIG, "match_attempts.csv"))
    pick = [
        r
        for r in table
        if cats.get(r["address"], "game") == "game"
        and r["address"] not in done
        and r["code"] < MAX_CODE
        and fan.get(r["address"], 0) >= MIN_CALLERS
    ]
    patterns = float_copies.blocked_functions(code, [(r["address"], r["code"]) for r in pick])
    pick = [r for r in pick if not any(k in patterns.get(r["address"], {}) for k in BLOCKING)]
    pick.sort(key=lambda r: (-fan[r["address"]], r["address"]))
    names = {s["vaddr"]: s["name"] for s in symbols.load()}
    cp = counterparts()
    out = []
    for i, r in enumerate(pick, 1):
        a = r["address"]
        c, f = cp.get(a, ("", ""))
        out.append((i, "%08x" % a, names.get(a, ""), fan[a], r["code"], c, f))
    return out


def render(code):
    buf = io.StringIO()
    w = csv.writer(buf, lineterminator="\n")
    w.writerow(["rank", "address", "name", "callers", "code", "counterpart", "file"])
    w.writerows(rows(code))
    return buf.getvalue()


def stats(code):
    rs = rows(code)
    bands = ((100, None), (50, 99), (20, 49), (10, 19))
    print("most_called: %d functions, %d code bytes" % (len(rs), sum(r[4] for r in rs)))
    for lo, hi in bands:
        sel = [r for r in rs if r[3] >= lo and (hi is None or r[3] <= hi)]
        label = "%d+" % lo if hi is None else "%d-%d" % (lo, hi)
        print("  %-7s callers: %4d functions, %6d code bytes" % (label, len(sel), sum(r[4] for r in sel)))
    print("  with a found counterpart: %d" % sum(1 for r in rs if r[5]))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true", help="compare with the committed CSV, write nothing")
    ap.add_argument("--stats", action="store_true", help="print the list's size, by caller band")
    args = ap.parse_args()
    if not os.path.exists(CODE):
        print("most_called: no orig/us/code.bin; extract it with tools/extract_code.py")
        return 77
    with open(CODE, "rb") as f:
        code = f.read()
    if args.stats:
        stats(code)
        return 0
    text = render(code)
    if args.check:
        with open(OUT) as f:
            same = f.read() == text
        print("most_called: %s" % ("up to date" if same else "differs; run python3 tools/most_called.py"))
        return 0 if same else 1
    with open(OUT, "w") as f:
        f.write(text)
    print("most_called: wrote %s, %d functions" % (os.path.relpath(OUT, ROOT), text.count("\n") - 1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
