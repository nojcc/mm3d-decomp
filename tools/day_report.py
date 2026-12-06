#!/usr/bin/env python3
"""Phase 5's day report: what was matched, and every attempt, for one day of work.

    python3 tools/day_report.py --day N --base COMMIT [--end COMMIT]

Matched functions are the C functions in src/ units of progress/report.json (at --end, by default
the working tree) that the base commit's report does not have. Every placed C function scores 100%
in objdiff and fills its piece (tools/checks/placed_match.py, compile.py). Each is credited to the
project its file's provenance header names.

Attempts are config/us/phase5_attempts.csv, one row per attempt: day, address, name, outcome
(match, near_miss, gate, blocked, skipped), words_off (tools/words_off.py, for near misses) and
reason. Day 1 logged only what did not land; its matches come from the report. From day 2 every
attempt is logged as it is made, matches included, and the report checks that the logged matches
are exactly the functions the report gained. Sizes come from config/us/functions.csv.
"""

import argparse
import csv
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BANDS = [(0, 64, "<64 B"), (64, 256, "64-255 B"), (256, 1024, "256 B-1 KB"), (1024, 1 << 30, ">=1 KB")]


def band(size):
    for lo, hi, name in BANDS:
        if lo <= size < hi:
            return name


def c_functions(report):
    out = {}
    for u in report["units"]:
        if not u["name"].startswith("src/"):
            continue
        for f in u.get("functions", []):
            out[(u["name"], f["name"])] = (int(f["size"]), f.get("fuzzy_match_percent", 0.0))
    return out


def source(unit, name):
    """The project a function's file's provenance header credits it to: each "from zeldaret/<project> (" opens
    a part of the header; a function named in a part is that project's, and the others are the last part's (its "the rest")."""
    for ext in (".cpp", ".c"):
        p = ROOT / (unit + ext)
        if not p.exists():
            continue
        text = p.read_text(errors="ignore")
        head = text[: text.find("*/", text.find("From ")) + 2] if "From " in text else ""
        parts = [(m.start(), m.group(1)) for m in re.finditer(r"[Ff]rom zeldaret/(mm|oot3d) \(", head)]
        if not parts:
            return "scratch"
        for k, (start, project) in enumerate(parts):
            end = parts[k + 1][0] if k + 1 < len(parts) else len(head)
            if len(parts) > 1 and re.search(r"\b%s\b" % re.escape(name), head[start:end]):
                return project
        return parts[0][1] if len(parts) == 1 else parts[-1][1]
    return "unknown"


def load_report(commit):
    if commit is None:
        return json.load(open(ROOT / "progress" / "report.json"))
    return json.loads(subprocess.check_output(["git", "show", commit + ":progress/report.json"], cwd=ROOT))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--day", type=int, required=True)
    ap.add_argument("--base", required=True, help="the last commit before the day's work")
    ap.add_argument("--end", default=None, help="the day's last commit (default: the working tree)")
    args = ap.parse_args()
    now, before = c_functions(load_report(args.end)), c_functions(load_report(args.base))
    new = {k: v for k, v in now.items() if k not in before}

    sizes = {int(r["address"], 16): int(r["size"]) for r in csv.DictReader(open(ROOT / "config/us/functions.csv"))}
    log = [r for r in csv.DictReader(open(ROOT / "config/us/phase5_attempts.csv")) if int(r["day"]) == args.day]
    logged_matches = [r for r in log if r["outcome"] == "match"]
    fails = [r for r in log if r["outcome"] != "match"]

    print("day %d: base %s, end %s" % (args.day, args.base, args.end or "working tree"))
    print("C functions: %d at base, %d at end" % (len(before), len(now)))
    print("matched: %d functions, %d bytes" % (len(new), sum(v[0] for v in new.values())))
    by_src = {}
    for (unit, name), (size, _) in new.items():
        s = source(unit, name)
        n, b = by_src.get(s, (0, 0))
        by_src[s] = (n + 1, b + size)
    for s in ("mm", "oot3d", "scratch"):
        n, b = by_src.pop(s, (0, 0))
        print("  from %-8s %3d functions, %6d bytes" % (s, n, b))
    for s in sorted(by_src):
        print("  from %-8s %3d functions, %6d bytes" % (s, by_src[s][0], by_src[s][1]))
    low = sorted((k, v) for k, v in now.items() if v[1] < 100.0)
    print("C functions objdiff scores below 100%%: %d" % len(low))
    for (unit, name), (size, pct) in low:
        print("  %s %s %d B %.2f%%" % (unit, name, size, pct))

    if args.day >= 2:
        names_new = {name for (_, name) in new}
        names_log = {r["name"] for r in logged_matches}
        if names_new != names_log:
            print(
                "LOG MISMATCH: matched but not logged: %s; logged but not matched: %s"
                % (sorted(names_new - names_log), sorted(names_log - names_new))
            )
        else:
            print("log: the %d logged matches are exactly the functions the report gained" % len(names_log))

    print("\nby size band: attempts, matches, rate")
    att, mat = {}, {}
    for size, _ in new.values():
        b = band(size)
        mat[b] = mat.get(b, 0) + 1
        if args.day < 2:
            att[b] = att.get(b, 0) + 1
    for r in log if args.day >= 2 else fails:
        b = band(sizes[int(r["address"], 16)])
        att[b] = att.get(b, 0) + 1
    for _, _, name in BANDS:
        a, m = att.get(name, 0), mat.get(name, 0)
        print("  %-11s %4d %4d  %s" % (name, a, m, ("%.0f%%" % (100.0 * m / a)) if a else "-"))
    print("  %-11s %4d %4d" % ("all", sum(att.values()), sum(mat.values())))

    print("\nnot committed: %d" % len(fails))
    for kind in ("gate", "blocked", "near_miss", "skipped"):
        rows = [r for r in fails if r["outcome"] == kind]
        print("%s: %d" % (kind, len(rows)))
        for r in rows:
            wo = (" %s words off" % r["words_off"]) if r["words_off"] else ""
            print("  %s %-44s %5d B%s  %s" % (r["address"], r["name"], sizes[int(r["address"], 16)], wo, r["reason"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
