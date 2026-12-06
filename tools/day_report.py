#!/usr/bin/env python3
"""Phase 5's day report: what was matched since a base commit, and what was tried and not committed.

    python3 tools/day_report.py [--base COMMIT]

Matched functions are the C functions in progress/report.json's src/ units that the base commit's
report does not have (every placed C function is byte-identical: the build checks code.bin's md5).
Each is credited to the project its file's provenance header names. Attempts that did not land are
config/us/phase5_attempts.csv: gate failures (the review rules) and near misses. Sizes of those come
from config/us/functions.csv.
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


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", default="ad1b15b")
    args = ap.parse_args()
    head = json.load(open(ROOT / "progress" / "report.json"))
    base = json.loads(subprocess.check_output(["git", "show", args.base + ":progress/report.json"], cwd=ROOT))
    now, before = c_functions(head), c_functions(base)
    new = {k: v for k, v in now.items() if k not in before}

    sizes = {int(r["address"], 16): int(r["size"]) for r in csv.DictReader(open(ROOT / "config/us/functions.csv"))}
    fails = list(csv.DictReader(open(ROOT / "config/us/phase5_attempts.csv")))

    print("base %s; %d C functions then, %d now" % (args.base, len(before), len(now)))
    print("matched since base: %d functions, %d bytes" % (len(new), sum(v[0] for v in new.values())))
    by_src = {}
    for (unit, name), (size, _) in new.items():
        s = source(unit, name)
        n, b = by_src.get(s, (0, 0))
        by_src[s] = (n + 1, b + size)
    for s in sorted(by_src):
        print("  from %-8s %3d functions, %6d bytes" % (s, by_src[s][0], by_src[s][1]))
    low = sorted((k, v) for k, v in now.items() if v[1] < 100.0)
    print("C functions objdiff scores below 100%% (the md5 check passes): %d" % len(low))
    for (unit, name), (size, pct) in low:
        print("  %s %s %d B %.2f%%" % (unit, name, size, pct))

    print("\nby size band: attempts, matches, rate")
    att, mat = {}, {}
    for size, _ in new.values():
        b = band(size)
        att[b] = att.get(b, 0) + 1
        mat[b] = mat.get(b, 0) + 1
    for r in fails:
        b = band(sizes[int(r["address"], 16)])
        att[b] = att.get(b, 0) + 1
    for _, _, name in BANDS:
        a, m = att.get(name, 0), mat.get(name, 0)
        print("  %-11s %4d %4d  %s" % (name, a, m, ("%.0f%%" % (100.0 * m / a)) if a else "-"))
    print("  %-11s %4d %4d" % ("all", sum(att.values()), sum(mat.values())))

    print("\nnot committed: %d" % len(fails))
    for kind in ("gate", "near_miss"):
        rows = [r for r in fails if r["outcome"] == kind]
        print("%s: %d" % (kind, len(rows)))
        for r in rows:
            print("  %s %-44s %5d B  %s" % (r["address"], r["name"], sizes[int(r["address"], 16)], r["reason"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
