#!/usr/bin/env python3
"""retry_queue.py: open near misses whose blocker may have changed since their last attempt.

A near miss is retried only with a named new reason (CONTRIBUTING section 6, the work order's retry rule). This
lists every open near miss (its latest row in config/us/match_attempts.csv is near_miss, and it is not placed now)
under 1 KB that has at least one of these since the commit that logged that row:

  header      a declaration in include/ that the function's C uses changed: a prototype of a function it calls,
              or a struct field it reads or writes whose name only one header (include/ or src/) declares (by
              name, on a changed line that declares it)
  callee      a function it calls (BL or a tail B in the game's code) is placed now and was not then, and it is
              in the near miss's own source file or the near miss's log row names it
  data        a word of its literal pool is the address of data a C file places now and did not then
  example     a function matched since then has the same code shape (tools/near_match.py's norm(), which leaves
              out struct offsets and addresses) and the same length

It reads git history, so it runs at review, not during a Cursor run. Writes CSV to stdout:
address,name,size,words_off,run,reasons.

    python3 tools/retry_queue.py > .cursor/retry_queue.csv
"""

import collections
import csv
import io
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from near_match import norm  # noqa: E402

BASE = 0x100000
LIMIT = 1024
IDENT = re.compile(r"[A-Za-z_]\w*")
PROTO = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
# a function declaration: one or more type words before the name (a call has none)
DECL = re.compile(
    r"^\s*(?:(?:extern|static|inline|virtual|const|struct|unsigned)\s+)*[A-Za-z_][\w:<>]*[\s\*&]+\**([A-Za-z_]\w*)\s*\("
)
STATEMENT = ("return", "else", "case", "goto", "delete", "new", "throw")
FIELD = re.compile(r"^\s*(?:/\*[^*]*\*/\s*)?[\w:<>\s\*]+?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*;")
LOG = "config/us/match_attempts.csv"


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=True).stdout


def show(rev, path):
    try:
        return git("show", "%s:%s" % (rev, path))
    except subprocess.CalledProcessError:
        return None


def row_commits():
    """Each attempts-log line -> the first commit that has it."""
    first = {}
    for rev in git("log", "--reverse", "--format=%H", "--", LOG).split():
        for line in show(rev, LOG).splitlines()[1:]:
            first.setdefault(line, rev)
    return first


def placed_at(rev, cache={}):  # noqa: B006 (a cache across calls)
    """Addresses of the functions placed at a commit: config/us/matched.csv there, or its progress report."""
    if rev in cache:
        return cache[rev]
    text = show(rev, "config/us/matched.csv")
    if text:
        out = {int(r["address"], 16) for r in csv.DictReader(io.StringIO(text))}
    else:
        addr = {}
        for r in csv.DictReader(io.StringIO(show(rev, "symbols/functions.csv") or "")):
            addr[r["name"]] = int(r["vaddr"], 16)
            if r.get("mangled"):
                addr[r["mangled"]] = int(r["vaddr"], 16)
        out = set()
        report = json.loads(show(rev, "progress/report.json") or "{}")
        for u in report.get("units", []):
            for f in u.get("functions", []):
                if f.get("fuzzy_match_percent") == 100.0:
                    n = f["name"]
                    m = re.match(r"FUN_([0-9a-fA-F]{8})$", n)
                    if n in addr or m:
                        out.add(addr.get(n, int(m.group(1), 16) if m else 0))
    cache[rev] = out
    return out


def unit_data_at(rev, cache={}):  # noqa: B006
    """Addresses of data a C file places at a commit (symbols/data.csv rows with a unit)."""
    if rev not in cache:
        text = show(rev, "symbols/data.csv") or ""
        cache[rev] = {int(r["vaddr"], 16) for r in csv.DictReader(io.StringIO(text)) if r.get("unit")}
    return cache[rev]


def declared_fields():
    """Field names the headers (include/ and src/) declare exactly once: a name many structs share says nothing
    on its own."""
    count = collections.Counter()
    for path in list((ROOT / "include").rglob("*.h")) + list((ROOT / "src").rglob("*.h")):
        for line in path.read_text(errors="replace").splitlines():
            body = line.split("//")[0]
            if PROTO.search(body):
                continue
            m = FIELD.match(body)
            if m:
                count[m.group(1)] += 1
    return {n for n, c in count.items() if c == 1}


def changed_decls(rev, cache={}):  # noqa: B006
    """(prototype names, field names) whose declaration in include/ changed between a commit and the working tree:
    the declaring lines differ once comments and spacing are left out (a moved or re-commented declaration is
    not a change)."""
    if rev not in cache:
        old, new = collections.defaultdict(set), collections.defaultdict(set)
        kind = {}
        for line in git("diff", "-U0", rev, "--", "include").splitlines():
            if line[:1] not in "+-" or line.startswith(("+++", "---")):
                continue
            body = re.sub(r"/\*.*?\*/", "", line[1:].split("//")[0])
            text = " ".join(body.split())
            if not text:
                continue
            m = DECL.match(body)
            if m and body.split()[0] not in STATEMENT:
                name, k = m.group(1), "proto"
            elif PROTO.search(body):
                continue  # a call or a macro, not a declaration
            else:
                m = FIELD.match(body)
                if not m:
                    continue
                name, k = m.group(1), "field"
            kind[name] = k
            (new if line[0] == "+" else old)[name].add(text)
        changed = {n for n in kind if old[n] != new[n]}
        cache[rev] = ({n for n in changed if kind[n] == "proto"}, {n for n in changed if kind[n] == "field"})
    return cache[rev]


def c_bodies():
    """Function name -> (its unit, the text of its C definition in src/, the NON_MATCHING context included)."""
    out = {}
    start = re.compile(r"^[\w][\w\s\*:<>,]*?\b(\w+)\s*\([^;]*$")
    for path in sorted((ROOT / "src").rglob("*.c*")):
        lines = path.read_text(errors="replace").splitlines()
        i = 0
        while i < len(lines):
            m = start.match(lines[i])
            if m and not lines[i].rstrip().endswith(";"):
                depth, j, text, opened = 0, i, [], False
                while j < len(lines):
                    text.append(lines[j])
                    depth += lines[j].count("{") - lines[j].count("}")
                    opened = opened or "{" in lines[j]
                    if opened and depth <= 0:
                        break
                    if not opened and lines[j].rstrip().endswith(";"):
                        break
                    j += 1
                if opened:
                    unit = str(path.relative_to(ROOT).with_suffix(""))
                    out.setdefault(m.group(1), (unit, "\n".join(text)))
                i = j + 1
            else:
                i += 1
    return out


def main():
    img = (ROOT / "orig/us/code.bin").read_bytes()
    table = {int(r["address"], 16): r for r in csv.DictReader(open(ROOT / "config/us/functions.csv"))}
    names = {int(r["vaddr"], 16): r["name"] for r in csv.DictReader(open(ROOT / "symbols/functions.csv"))}
    unit_now = {int(r["address"], 16): r["unit"] for r in csv.DictReader(open(ROOT / "config/us/matched.csv"))}
    placed_now = set(unit_now)
    unique_fields = declared_fields()
    data_now = {int(r["vaddr"], 16) for r in csv.DictReader(open(ROOT / "symbols/data.csv")) if r.get("unit")}
    first = row_commits()
    rows = list(csv.DictReader(open(ROOT / LOG)))
    with open(ROOT / LOG) as f:
        lines = f.read().splitlines()[1:]
    latest = {}
    for r, line in zip(rows, lines):
        latest[r["address"]] = (r, line)

    def words(a):
        c = int(table[a]["code"])
        return struct.unpack_from("<%dI" % (c // 4), img, a - BASE)

    def shape(a):
        return tuple(norm(w) for w in words(a))

    def callees(a):
        out = set()
        for i, w in enumerate(words(a)):
            if (w >> 25) & 7 == 5 and (w >> 28) != 0xF:
                off = w & 0xFFFFFF
                off -= (1 << 24) if off & 0x800000 else 0
                t = a + i * 4 + 8 + off * 4
                if t in table and t != a:
                    out.add(t)
        return out

    def pool(a):
        c, s = int(table[a]["code"]), int(table[a]["size"])
        return set(struct.unpack_from("<%dI" % ((s - c) // 4), img, a - BASE + c)) if s > c else set()

    bodies = c_bodies()
    shapes_now = collections.defaultdict(set)
    for a in placed_now:
        if a in table and table[a]["thumb"] == "0" and int(table[a]["code"]) >= 16:
            shapes_now[shape(a)].add(a)

    w = csv.writer(sys.stdout, lineterminator="\n")
    w.writerow(["address", "name", "size", "words_off", "run", "reasons"])
    count = total = 0
    for addr_s, (r, line) in sorted(latest.items()):
        a = int(addr_s, 16)
        if r["outcome"] != "near_miss" or a in placed_now or a not in table:
            continue
        size = int(table[a]["size"])
        if size >= LIMIT or table[a]["thumb"] == "1":
            continue
        rev = first.get(line)
        if rev is None:
            continue
        reasons = []
        unit, body = bodies.get(r["name"], ("", ""))
        calls = set(PROTO.findall(body))
        members = set(re.findall(r"(?:->|\.)\s*([A-Za-z_]\w*)", body))
        protos, fields = changed_decls(rev)
        hit = sorted((protos & calls) | (fields & members & unique_fields) - {r["name"]})
        if hit:
            reasons.append("header: " + ", ".join(hit[:5]))
        then = placed_at(rev)
        new_callees = sorted(
            names.get(t, "FUN_%08x" % t)
            for t in callees(a)
            if t in placed_now
            and t not in then
            and (unit_now[t] == unit or names.get(t, "FUN_%08x" % t) in r["reason"])
        )
        if new_callees:
            reasons.append("callee placed: " + ", ".join(new_callees[:5]))
        new_data = sorted(d for d in pool(a) if d in data_now and d not in unit_data_at(rev))
        if new_data:
            reasons.append("data placed: " + ", ".join("%08x" % d for d in new_data[:5]))
        twins = sorted(t for t in shapes_now.get(shape(a), ()) if t not in then and t != a)
        if twins:
            reasons.append("example: " + ", ".join(names.get(t, "FUN_%08x" % t) for t in twins[:3]))
        if reasons:
            w.writerow([addr_s, r["name"], size, r["words_off"], r["run"], "; ".join(reasons)])
            count += 1
            total += size
    print("retry_queue: %d near misses, %d bytes" % (count, total), file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
