#!/usr/bin/env python3
"""text_coverage.py: the progress figures must account for all of .text.

Adapted from God Hand's scripts/checks/text_coverage.py. The report's total_code is a
sum of function sizes, so code that sits in no function would drop out of the
denominator unseen, and a matched count that no source supports would inflate the
numerator. This re-derives both from committed text only, no game data:

  config/us/functions.csv   the pieces must cover .text (config/versions.json) exactly,
                            with no gap or overlap; code <= size; kind is func, pad or
                            data;
  progress/report.json      must list every func piece exactly once, by its name
                            (symbols/functions.csv, the mangled name for C++, else
                            FUN_<address>), with the
                            piece's code size, and no pad or data piece; so its
                            total_code is the sum of the func code sizes;
  src/                      every matched function must be defined in its unit's
                            source file, and a unit with no source matches nothing.

Exit codes: 0 pass, 1 fail, 77 a tracked input is absent.
"""

import csv
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import symbols  # noqa: E402

VERSION = "us"
# The allocation operators' mangled names, and how a source file spells them.
OPERATORS = (
    ("_Znw", r"operator new"),
    ("_Zna", r"operator new\[\]"),
    ("_Zdl", r"operator delete"),
    ("_Zda", r"operator delete\[\]"),
)


def load_table(path):
    rows = []
    with open(path) as f:
        for r in csv.DictReader(f):
            rows.append(
                dict(
                    address=int(r["address"], 16),
                    size=int(r["size"]),
                    code=int(r["code"]),
                    thumb=r["thumb"] == "1",
                    kind=r["kind"],
                )
            )
    return rows


def load_names(path):
    """address -> the name the report uses: the mangled name for C++ (tools/symbols.py)."""
    with open(path) as f:
        return {int(r["vaddr"], 16): r.get("mangled") or r["name"] for r in csv.DictReader(f)}


def defines(source, name):
    """True if the source file defines (not just declares) the function; a C++ function by its
    qualified name (Class::Method)."""
    if name.startswith("__ARM_common_"):
        # armcc's own out-of-line helpers (e.g. __ARM_common_memclr4_8 for memset(p, 0, 8)): the unit's C emits
        # them without naming them, so a matched one counts as defined by the unit that emits it
        return True
    m = re.match(r"__sti___\d+_(\w+)_cpp(_[0-9a-f]+)?$", name)
    if m:
        # armcc's dynamic initialiser for the file's statics built by a constructor (docs/compiler.md, "File-scope
        # dynamic initialisers"): the unit emits it without naming it, and its name carries the file's; a file with no function of its own gives no hash
        return os.path.basename(source) == m.group(1) + ".cpp"
    operator = next((o for prefix, o in OPERATORS if name.startswith(prefix)), None)
    name = symbols.demangle(name) or name
    with open(source) as f:
        text = f.read()
    if operator:
        return re.search(r"\b%s\s*\([^;{)]*\)\s*(throw\(\)\s*)?\{" % operator, text) is not None
    if has_body(text, name):
        return True
    # a method defined in its class's body, in a header the file includes (docs/grezzo_classes.md: a derived class
    # that inlines the method needs its body there); the unit emits it as its vtable's slot
    cls, sep, method = name.rpartition("::")
    if not sep:
        return False
    for inc in re.findall(r'^#include "([^"]+)"', text, re.M):
        path = os.path.join(ROOT, "include", inc)
        if not os.path.exists(path):
            continue
        with open(path) as f:
            header = f.read()
        body = re.search(r"\b(?:class|struct)\s+%s\b[^;{]*\{(.*?)^\};" % re.escape(cls), header, re.M | re.S)
        if body and has_body(body.group(1), method):
            return True
    return False


def has_body(text, name):
    """True if text has name, its parameter list, a constructor's initialiser list if any, then a body brace (not a
    semicolon). A destructor's name starts with ~, where \\b never matches."""
    return (
        re.search(r"(?<!\w)%s\s*\([^;{)]*(\([^)]*\)[^;{)]*)*\)\s*(const\s*)?(:[^:;{][^;{]*)?\{" % re.escape(name), text)
        is not None
    )


def check_table(rows, lo, hi):
    problems = []
    if not rows:
        return ["the function table is empty"]
    if rows[0]["address"] != lo:
        problems.append("the table starts at %08x, .text at %08x" % (rows[0]["address"], lo))
    for a, b in zip(rows, rows[1:]):
        if a["address"] + a["size"] != b["address"]:
            problems.append(
                "%08x + 0x%x is %08x, but the next piece starts at %08x"
                % (a["address"], a["size"], a["address"] + a["size"], b["address"])
            )
    end = rows[-1]["address"] + rows[-1]["size"]
    if end != hi:
        problems.append("the table ends at %08x, .text at %08x" % (end, hi))
    for r in rows:
        if r["kind"] not in ("func", "pad", "data"):
            problems.append("%08x: unknown kind %r" % (r["address"], r["kind"]))
        if not 0 < r["code"] <= r["size"]:
            problems.append("%08x: code %d not in (0, %d]" % (r["address"], r["code"], r["size"]))
    return problems


def check_report(report, rows, names):
    problems = []
    want = {}
    for r in rows:
        if r["kind"] == "func":
            want[names.get(r["address"], "FUN_%08x" % r["address"])] = r
    skipped = {names.get(r["address"], "FUN_%08x" % r["address"]) for r in rows if r["kind"] != "func"}
    seen = set()
    matched = []
    for u in report["units"]:
        src = (u.get("metadata") or {}).get("source_path")
        for f in u.get("functions", []):
            n = f["name"]
            if n in skipped:
                problems.append("%s: %s is padding or data, not a function" % (u["name"], n))
                continue
            if n not in want:
                problems.append("%s: %s is in no func piece of the table" % (u["name"], n))
                continue
            if n in seen:
                problems.append("%s: %s is listed twice" % (u["name"], n))
            seen.add(n)
            if int(f["size"]) != want[n]["code"]:
                problems.append(
                    "%s: %s is %s bytes in the report, %d in the table" % (u["name"], n, f["size"], want[n]["code"])
                )
            if f.get("fuzzy_match_percent") == 100.0:
                matched.append(n)
                if not src:
                    problems.append("%s: %s is matched but the unit has no source" % (u["name"], n))
                elif not os.path.exists(os.path.join(ROOT, src)):
                    problems.append("%s: source %s is absent" % (u["name"], src))
                elif not defines(os.path.join(ROOT, src), n):
                    problems.append("%s: %s is matched but %s does not define it" % (u["name"], n, src))
    missing = sorted(set(want) - seen)
    if missing:
        problems.append("%d func piece(s) are in no unit, e.g. %s" % (len(missing), ", ".join(missing[:5])))
    total = sum(r["code"] for r in want.values())
    m = report["measures"]
    if int(m["total_code"]) != total:
        problems.append("total_code is %s, the func pieces sum to %d" % (m["total_code"], total))
    if int(m["total_functions"]) != len(want):
        problems.append("total_functions is %s, the table has %d func pieces" % (m["total_functions"], len(want)))
    return problems, total, matched


def main():
    table = os.path.join(ROOT, "config", VERSION, "functions.csv")
    report_path = os.path.join(ROOT, "progress", "report.json")
    for p in (
        table,
        report_path,
        os.path.join(ROOT, "config", "versions.json"),
        os.path.join(ROOT, "symbols", "functions.csv"),
    ):
        if not os.path.exists(p):
            print("text_coverage: %s is absent" % os.path.relpath(p, ROOT))
            return 77
    with open(os.path.join(ROOT, "config", "versions.json")) as f:
        text = json.load(f)[VERSION]["text"]
    lo, hi = int(text["start"], 16), int(text["end"], 16)
    rows = load_table(table)
    names = load_names(os.path.join(ROOT, "symbols", "functions.csv"))
    with open(report_path) as f:
        report = json.load(f)
    problems = check_table(rows, lo, hi)
    p2, total, matched = check_report(report, rows, names)
    problems += p2
    for p in problems[:50]:
        print("text_coverage: " + p)
    if problems:
        print("text_coverage: %d problem(s)" % len(problems))
        return 1
    kinds = {}
    for r in rows:
        kinds[r["kind"]] = kinds.get(r["kind"], 0) + r["size"]
    print(
        "text_coverage: .text 0x%x-0x%x = %d bytes: func %d (code %d), pad %d, data %d"
        % (lo, hi, hi - lo, kinds.get("func", 0), total, kinds.get("pad", 0), kinds.get("data", 0))
    )
    count = {}
    for r in rows:
        count[r["kind"]] = count.get(r["kind"], 0) + 1
    print(
        "text_coverage: %d rows in config/%s/functions.csv = %d func (the report's %s functions) + %d pad + %d data"
        % (
            len(rows),
            VERSION,
            count.get("func", 0),
            report["measures"]["total_functions"],
            count.get("pad", 0),
            count.get("data", 0),
        )
    )
    print("text_coverage: %d matched function(s), each defined in its unit's source" % len(matched))
    return 0


if __name__ == "__main__":
    sys.exit(main())
