#!/usr/bin/env python3
"""The run report: what was matched, and every attempt to match a function, for one run.

    python3 tools/run_report.py --run N --base COMMIT [--end COMMIT]

Matched functions are the C functions in src/ units of progress/report.json (at --end, by default
the working tree) whose address (symbols/functions.csv at the same commit) the base commit's report does not
have. A function renamed since the base (a name that lost its evidence, now FUN_<address>) is placed at both
and is not a match; the report counts such renames, and their log rows (outcome match at an address placed at
the base) are left out of the attempts. Every placed C function scores 100%
in objdiff and fills its piece (tools/checks/placed_match.py, compile.py). Each is credited to the
project its file's provenance header names.

Attempts are config/us/match_attempts.csv, one row per attempt: run, address, name, outcome
(match, near_miss, gate, blocked, skipped), words_off (tools/words_off.py, for near misses) and
reason. Run 1 logged only what did not land; its matches come from the report. From run 2 every
attempt is logged as it is made, matches included, and the report checks that the logged matches
are exactly the functions the report gained. Sizes come from config/us/functions.csv.

From run 3 a function can be tried more than once in a run (a near miss re-run after a header change, a skip
re-run once the call it lacked was declared); its last row is its outcome, and the band table counts functions,
each once, by that outcome. The report also gives the candidates config/us/candidates.csv found a counterpart for
that no run's log has tried, and every near miss still open over all runs (its last row a near_miss), with its
words off.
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


def fun_address(name):
    """The address in a FUN_<address> name, which needs no symbol row; else None."""
    return int(name[4:], 16) if re.fullmatch(r"FUN_[0-9a-f]{8}", name) else None


def symbol_addresses(commit):
    """name -> address from symbols/functions.csv at a commit (the working tree when None)."""
    if commit is None:
        text = open(ROOT / "symbols" / "functions.csv").read()
    else:
        text = subprocess.check_output(["git", "show", commit + ":symbols/functions.csv"], cwd=ROOT).decode()
    out = {}
    for r in csv.DictReader(text.splitlines()):
        out[r["name"]] = int(r["vaddr"], 16)
        if r.get("mangled"):
            out[r["mangled"]] = int(r["vaddr"], 16)  # the report names a C++ function by armcc's symbol
    return out


def load_report(commit):
    if commit is None:
        return json.load(open(ROOT / "progress" / "report.json"))
    return json.loads(subprocess.check_output(["git", "show", commit + ":progress/report.json"], cwd=ROOT))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--run", type=int, required=True)
    ap.add_argument("--base", required=True, help="the last commit before the run's work")
    ap.add_argument("--end", default=None, help="the run's last commit (default: the working tree)")
    args = ap.parse_args()
    report_now, report_before = load_report(args.end), load_report(args.base)
    now, before = c_functions(report_now), c_functions(report_before)
    addr_now, addr_before = symbol_addresses(args.end), symbol_addresses(args.base)
    placed_before = {addr_before.get(name, name) for (_, name) in before}
    new = {k: v for k, v in now.items() if addr_now.get(k[1], k[1]) not in placed_before}
    renamed = sorted(k[1] for k in now if k not in before and k not in new)

    sizes = {int(r["address"], 16): int(r["size"]) for r in csv.DictReader(open(ROOT / "config/us/functions.csv"))}
    all_rows = list(csv.DictReader(open(ROOT / "config/us/match_attempts.csv")))
    log = [r for r in all_rows if int(r["run"]) == args.run]
    if args.run >= 3:
        last = {}
        for r in log:
            last[r["address"]] = r
        print("attempt rows in run %d: %d, for %d functions" % (args.run, len(log), len(last)))
        log = list(last.values())
    base_addrs = {a for a in placed_before if isinstance(a, int)}
    renames = [r for r in log if r["outcome"] == "match" and int(r["address"], 16) in base_addrs]
    log = [r for r in log if r not in renames]
    logged_matches = [r for r in log if r["outcome"] == "match"]
    fails = [r for r in log if r["outcome"] != "match"]

    print("run %d: base %s, end %s" % (args.run, args.base, args.end or "working tree"))
    # code bytes lead, the function count follows: the share of code is the project's progress figure
    for label, r in (("base", report_before), ("end", report_now)):
        m = r["measures"]
        code, done = int(m.get("total_code", 0)), int(m.get("matched_code", 0))
        print(
            "%-5s %d of %d bytes of code (%.4f%%), %d C functions"
            % (label + ":", done, code, 100.0 * done / code if code else 0, len(before if label == "base" else now))
        )
    print("matched: %d bytes, in %d functions" % (sum(v[0] for v in new.values()), len(new)))
    print("renamed, placed at base under another name: %d (%d log rows)" % (len(renamed), len(renames)))
    by_src = {}
    for (unit, name), (size, _) in new.items():
        s = source(unit, name)
        n, b = by_src.get(s, (0, 0))
        by_src[s] = (n + 1, b + size)
    for s in ("mm", "oot3d", "scratch"):
        n, b = by_src.pop(s, (0, 0))
        print("  from %-8s %6d bytes, %4d functions" % (s, b, n))
    for s in sorted(by_src):
        print("  from %-8s %6d bytes, %4d functions" % (s, by_src[s][1], by_src[s][0]))
    low = sorted((k, v) for k, v in now.items() if v[1] < 100.0)
    print("C functions objdiff scores below 100%%: %d" % len(low))
    for (unit, name), (size, pct) in low:
        print("  %s %s %d B %.2f%%" % (unit, name, size, pct))

    if args.run >= 2:
        # by address where the symbol table has one, so a C++ method (mangled in the report) meets its log row
        names_new = {addr_now.get(name) or fun_address(name) or name for (_, name) in new}
        names_log = {int(r["address"], 16) for r in logged_matches}
        if names_new != names_log:
            show = lambda xs: sorted("%08x" % x if isinstance(x, int) else x for x in xs)  # noqa: E731
            print(
                "LOG MISMATCH: matched but not logged: %s; logged but not matched: %s"
                % (show(names_new - names_log), show(names_log - names_new))
            )
        else:
            print("log: the %d logged matches are exactly the functions the report gained" % len(names_log))

    print("\nby size band: attempts, matches, rate")
    att, mat = {}, {}
    for size, _ in new.values():
        b = band(size)
        mat[b] = mat.get(b, 0) + 1
        if args.run < 2:
            att[b] = att.get(b, 0) + 1
    for r in log if args.run >= 2 else fails:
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

    tried = {r["address"] for r in all_rows}
    placed = {a for a, _ in matched_addresses()}
    cands = [r for r in csv.DictReader(open(ROOT / "config/us/candidates.csv")) if r["found"] == "1"]
    untried = [r for r in cands if r["address"] not in tried and int(r["address"], 16) not in placed]
    print(
        "\ncandidates with a counterpart: %d; tried in some run: %d; untried: %d"
        % (len(cands), sum(1 for r in cands if r["address"] in tried), len(untried))
    )

    final = {}
    for r in all_rows:
        final[r["address"]] = r
    open_nm = sorted(
        (r for r in final.values() if r["outcome"] == "near_miss"), key=lambda r: (int(r["words_off"] or 0), r["name"])
    )
    print("\nnear misses still open, all runs: %d" % len(open_nm))
    for r in open_nm:
        print(
            "  run %s %s %-44s %5s B %4s words off  %s"
            % (r["run"], r["address"], r["name"], sizes.get(int(r["address"], 16), "?"), r["words_off"], r["reason"])
        )
    return 0


def matched_addresses():
    """(address, name) of every C function in symbols/functions.csv that a src/ unit defines (report.json)."""
    names = {}
    for r in csv.reader(open(ROOT / "symbols/functions.csv")):
        if r and r[0] != "vaddr":
            names[r[1]] = int(r[0], 16)
    rep = json.load(open(ROOT / "progress/report.json"))
    out = []
    for u in rep["units"]:
        if u["name"].startswith("src/"):
            for f in u.get("functions", []):
                n = f["name"]
                if n in names:
                    out.append((names[n], n))
    return out


if __name__ == "__main__":
    raise SystemExit(main())
