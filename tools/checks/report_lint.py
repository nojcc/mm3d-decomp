#!/usr/bin/env python3
"""report_lint.py: internal-consistency check for progress/report.json.

Adapted from God Hand's scripts/checks/report_lint.py. objdiff-cli writes the report
from the contributor's own code.bin, so CI cannot regenerate it. The committed report
is what decomp.dev reads and what the badges show, so a hand-edited headline (more
matched bytes or functions than the detail supports) would otherwise go unnoticed.

This re-derives the headline measures from the per-unit and per-function detail in
the same file and fails on any disagreement. It proves the report is self-consistent;
tools/checks/text_coverage.py ties it to the committed function table and sources.

Checks:
  - measures and units are present; counts and byte totals are integers and
    matched <= total;
  - every *_percent is in [0, 100] and agrees with its integers;
  - total_units == len(units);
  - total_functions, matched_functions, total_code and matched_code equal the
    count, the 100%-matched count and the summed sizes of the per-function detail,
    for the whole report and for each unit;
  - no function name appears in two units.

Usage:
    python3 tools/checks/report_lint.py          lint progress/report.json
    python3 tools/checks/report_lint.py PATH     lint another file

Exit codes: 0 consistent, 1 inconsistent, 77 no report.
"""
import argparse
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DEFAULT_REPORT = os.path.join(ROOT, "progress", "report.json")

PCT_TOL = 0.05  # objdiff writes rounded floats; never trip on rounding
INT_FIELDS = ("matched_code", "total_code", "matched_functions", "total_functions")


def to_int(v):
    try:
        return int(v)
    except (TypeError, ValueError):
        return None


def pct(num, den):
    return 100.0 if den == 0 else 100.0 * num / den


def derive(functions):
    """(total_code, matched_code, total_functions, matched_functions) from the detail."""
    tc = mc = tf = mf = 0
    for f in functions:
        size = to_int(f.get("size"))
        if size is None:
            raise ValueError("function %r has no integer size" % f.get("name"))
        tc += size
        tf += 1
        if f.get("fuzzy_match_percent") == 100.0:
            mc += size
            mf += 1
    return tc, mc, tf, mf


def check_measures(where, m, derived):
    problems = []
    vals = {}
    for k in INT_FIELDS:
        vals[k] = to_int(m.get(k, 0))
        if vals[k] is None:
            problems.append("%s: %s is not an integer: %r" % (where, k, m.get(k)))
    if problems:
        return problems
    for a, b in (("matched_code", "total_code"), ("matched_functions", "total_functions")):
        if vals[a] > vals[b]:
            problems.append("%s: %s %d > %s %d" % (where, a, vals[a], b, vals[b]))
    for k, v in m.items():
        if k.endswith("_percent") and not (isinstance(v, (int, float)) and 0.0 <= v <= 100.0):
            problems.append("%s: %s out of range: %r" % (where, k, v))
    for k, num, den in (("matched_code_percent", "matched_code", "total_code"),
                        ("matched_functions_percent", "matched_functions", "total_functions")):
        if k in m and abs(m[k] - pct(vals[num], vals[den])) > PCT_TOL:
            problems.append("%s: %s %.6f but %s/%s gives %.6f"
                            % (where, k, m[k], num, den, pct(vals[num], vals[den])))
    tc, mc, tf, mf = derived
    for k, want in (("total_code", tc), ("matched_code", mc), ("total_functions", tf),
                    ("matched_functions", mf)):
        if vals[k] != want:
            problems.append("%s: %s is %d but the function detail gives %d" % (where, k, vals[k], want))
    return problems


def lint_report(report):
    """Return a list of problems (empty: consistent)."""
    if not isinstance(report, dict):
        return ["the report is not a JSON object"]
    measures, units = report.get("measures"), report.get("units")
    if not isinstance(measures, dict):
        return ["measures is missing or not an object"]
    if not isinstance(units, list):
        return ["units is missing or not a list"]
    problems = []
    every = []
    owner = {}
    for u in units:
        name = u.get("name", "?")
        funcs = u.get("functions", [])
        try:
            d = derive(funcs)
        except ValueError as e:
            problems.append("%s: %s" % (name, e))
            continue
        problems += check_measures(name, u.get("measures", {}), d)
        for f in funcs:
            fn = f.get("name")
            if fn in owner:
                problems.append("%s is in both %s and %s" % (fn, owner[fn], name))
            owner[fn] = name
        every += funcs
    try:
        problems += check_measures("report", measures, derive(every))
    except ValueError as e:
        problems.append("report: %s" % e)
    if to_int(measures.get("total_units")) != len(units):
        problems.append("report: total_units is %r but there are %d units"
                        % (measures.get("total_units"), len(units)))
    return problems


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("report", nargs="?", default=DEFAULT_REPORT)
    args = ap.parse_args(argv)
    if not os.path.exists(args.report):
        print("report_lint: %s is absent" % args.report)
        return 77
    with open(args.report) as f:
        try:
            report = json.load(f)
        except json.JSONDecodeError as e:
            print("report_lint: not JSON: %s" % e)
            return 1
    problems = lint_report(report)
    for p in problems:
        print("report_lint: " + p)
    if problems:
        print("report_lint: %d problem(s)" % len(problems))
        return 1
    m = report["measures"]
    print("report_lint: consistent: %s of %s bytes, %s of %s functions, %d units"
          % (m.get("matched_code"), m.get("total_code"), m.get("matched_functions"),
             m.get("total_functions"), len(report["units"])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
