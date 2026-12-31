"""function_table.py: what the generated tables say about every function in .text, for the project site.

Reads only files that tools write: config/us/functions.csv, matched.csv, unmatched.csv, progress_categories.csv,
candidates.csv, source_attribution.csv and call_graph.csv, and the progress report. Names, addresses, sizes and calls
only: no game data.

A function's status is what the build and the source show: matched (placed by the build), written (a file has C for
it that does not match) or unwritten (no C yet).
"""

import bisect
import collections
import csv
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import callgraph  # noqa: E402

# The orders the site's columns index. site/app/data/schema.ts holds the same lists and fails the build if they differ.
STATUSES = ["matched", "written", "unwritten"]
GROUPS = ["engine", "actors", "effects", "grezzo", "unsorted", "unattributed", "runtime", "sdk"]
MATCHED, WRITTEN, NONE = range(3)
REGION = 0x80000  # code in no file yet is grouped by 512 KB of addresses
GAP = "compiler: "  # candidates.csv's mark for a pattern the compiler never makes (tools/float_copies.py)


def heights(nodes, calls):
    """{function: the longest chain of calls below it}, 0 for a leaf. Functions that call each other in a circle share
    one height (Tarjan's strongly connected components, without recursion)."""
    index, low, component, height = {}, {}, {}, []
    stack, on_stack = [], set()
    for root in nodes:
        if root in index:
            continue
        index[root] = low[root] = len(index)
        stack.append(root)
        on_stack.add(root)
        work = [(root, iter(calls.get(root, ())))]
        while work:
            v, targets = work[-1]
            for w in targets:
                if w not in index:
                    index[w] = low[w] = len(index)
                    stack.append(w)
                    on_stack.add(w)
                    work.append((w, iter(calls.get(w, ()))))
                    break
                if w in on_stack:
                    low[v] = min(low[v], index[w])
            else:
                work.pop()
                if work:
                    low[work[-1][0]] = min(low[work[-1][0]], low[v])
                if low[v] == index[v]:
                    # Components come out callees first, so the heights below this one are known.
                    members = stack[stack.index(v) :] if stack[-1] != v else [v]
                    del stack[-len(members) :]
                    on_stack.difference_update(members)
                    for m in members:
                        component[m] = len(height)
                    below = [
                        height[component[w]] for m in members for w in calls.get(m, ()) if component[w] != component[v]
                    ]
                    height.append(max(below, default=-1) + 1)
    return {v: height[component[v]] for v in nodes}


def file_key(unit):
    """A source file as the site names it: src/ and a split file's number left out."""
    return re.sub(r"_\d+$", "", re.sub(r"^src/", "", unit))


def counterpart_file(path):
    """Our file for a counterpart's: src/overlays/actors/ovl_En_Dg/z_en_dg.c is game/actors/En_Dg/z_en_dg."""
    stem = os.path.splitext(path)[0].split("/")
    if stem[:2] == ["src", "overlays"] and len(stem) >= 5:
        folder = stem[3][4:] if stem[3].startswith("ovl_") else stem[3]
        return "game/%s/%s/%s" % (stem[2], folder, stem[4])
    if stem[:2] == ["src", "code"] and len(stem) >= 3:
        return "game/" + stem[2]
    if stem[:2] == ["src", "game"]:
        return "/".join(stem[1:])
    return None


def best_counterpart(row):
    """(found, file) of a candidates.csv row's best-scored counterpart. The first of `alternatives` is the best by the
    code alone; the row's own pick can be a later one, chosen by the attempts log, and is used only when it is the same."""
    first = row["alternatives"].split("; ")[0]
    if not first or first.endswith(" not found"):
        return False, None
    same = first.split(" ")[0] == row["counterpart"]
    return True, counterpart_file(row["file"]) if same else None


class FunctionTable:
    def __init__(self, root, report):
        def table(name):
            with open(os.path.join(root, "config", "us", name)) as f:
                return list(csv.DictReader(f))

        def by_address(name, column="address"):
            return {int(r[column], 16): r for r in table(name)}

        rows = table("functions.csv")
        self.start = int(rows[0]["address"], 16)
        self.end = int(rows[-1]["address"], 16) + int(rows[-1]["size"])
        rows = [r for r in rows if r["kind"] == "func"]
        self.size = {int(r["address"], 16): int(r["code"]) for r in rows}
        self.thumb = {int(r["address"], 16) for r in rows if r["thumb"] == "1"}
        self.addresses = sorted(self.size)

        matched, unmatched = by_address("matched.csv"), by_address("unmatched.csv")
        both = {**unmatched, **matched}
        missing = [a for a in self.addresses if a not in both]
        if missing:
            raise ValueError("%08x is in neither matched.csv nor unmatched.csv; run tools/progress.sh" % missing[0])
        self.names = {a: both[a]["name"] for a in self.addresses}
        self.unit = {a: both[a]["unit"] for a in self.addresses if both[a]["unit"]}
        self.status = {a: MATCHED if a in matched else WRITTEN if a in self.unit else NONE for a in self.addresses}
        self.source = {
            u["name"]: u["metadata"]["source_path"]
            for u in report["units"]
            if (u.get("metadata") or {}).get("source_path")
        }

        self.category = {a: r["category"] for a, r in by_address("progress_categories.csv").items()}
        self.gap, self.has_counterpart, self.counterpart = {}, set(), {}
        for a, r in by_address("candidates.csv").items():
            if r["blocked"].startswith(GAP):
                self.gap[a] = r["blocked"][len(GAP) :]
            found, name = best_counterpart(r)
            if found:
                self.has_counterpart.add(a)
            if name:
                self.counterpart[a] = name
        self.asserted = {}
        for r in table("source_attribution.csv"):
            name = "game/grezzo/" + os.path.splitext(r["file"])[0]
            self.asserted.setdefault(int(r["function"], 16), name)

        # A function the table no longer has (its row was split or merged) is left out.
        graph = callgraph.load_calls(os.path.join(root, "config", "us", "call_graph.csv"))
        self.calls = {a: [t for t in ts if t in self.size] for a, ts in graph.items() if a in self.size}
        self.callers = collections.Counter(t for ts in self.calls.values() for t in ts)
        self.height = heights(self.addresses, self.calls)
        # Functions with C in a named file, in address order: a function between two of one file is in that file.
        self.anchors = [a for a in self.addresses if a in self.unit and "/unsorted/" not in self.unit[a]]

    def is_game(self, a):
        return self.category.get(a, "game") == "game"

    def between(self, a):
        """The actor or effect file of the functions on both sides of this one, if it is one file."""
        i = bisect.bisect_left(self.anchors, a)
        if 0 < i < len(self.anchors):
            before, after = (file_key(self.unit[self.anchors[k]]) for k in (i - 1, i))
            if before == after and after.startswith(("game/actors/", "game/effects/", "game/fbdemos/")):
                return after
        return None

    def file(self, a):
        """The file a function is in, or belongs in by its evidence; an actor's folder counts as one file."""
        f = file_key(self.unit[a]) if a in self.unit else None
        if not f and self.is_game(a):
            f = self.counterpart.get(a) or self.between(a) or self.asserted.get(a)
        if not f:
            return "%s/not attributed/0x%06X" % (self.category.get(a, "game"), a - a % REGION)
        parts = f.split("/")
        if parts[0] == "game" and len(parts) >= 3 and parts[1] in ("actors", "effects", "fbdemos"):
            return "/".join(parts[:3])
        return f

    def group(self, a, name):
        if not self.is_game(a):
            return self.category[a]
        if "not attributed" in name:
            return "unattributed"
        folder = name.split("/")[1]
        folders = {"actors": "actors", "effects": "effects", "fbdemos": "effects"}
        folders.update(grezzo="grezzo", unsorted="unsorted")
        return folders.get(folder, "engine")


def deltas(values):
    """Each value less the one before it: smaller to send than the values."""
    return [b - a for a, b in zip([0] + values, values)]


def tables(code):
    """{file name: contents} of the site's data about functions. Every column has one entry per function, in address
    order. functions.json is what every page needs; metrics.json and calls.json are for the code views; evidence.json
    is read only while the site is built."""
    number = {a: i for i, a in enumerate(code.addresses)}
    files, file_index, sources, source_index = [], {}, [], {}
    file_column, source_column = [], []
    for a in code.addresses:
        name = code.file(a)
        if name not in file_index:
            file_index[name] = len(files)
            files.append([name, GROUPS.index(code.group(a, name))])
        file_column.append(file_index[name])
        path = code.source[code.unit[a]] if a in code.unit else None
        if path and path not in source_index:
            source_index[path] = len(sources)
            sources.append(path)
        source_column.append(source_index[path] if path else -1)
    calls = [sorted(number[t] for t in code.calls.get(a, ())) for a in code.addresses]
    gaps = collections.defaultdict(list)
    for a, pattern in sorted(code.gap.items()):
        if a in number:
            gaps[pattern].append(number[a])
    return {
        "functions.json": {
            "text": [code.start, code.end],
            "statuses": STATUSES,
            "groups": GROUPS,
            "files": files,
            "sources": sources,
            "address": deltas(code.addresses),
            "name": [None if code.names[a] == "FUN_%08x" % a else code.names[a] for a in code.addresses],
            "size": [code.size[a] for a in code.addresses],
            "status": [code.status[a] for a in code.addresses],
            "file": file_column,
            "source": source_column,
            "thumb": [number[a] for a in code.addresses if a in code.thumb],
        },
        "metrics.json": {
            "callers": [code.callers[a] for a in code.addresses],
            "height": [code.height[a] for a in code.addresses],
        },
        "calls.json": {
            "count": [len(targets) for targets in calls],
            "callee": [d for targets in calls for d in deltas(targets)],
        },
        "evidence.json": {
            "counterpart": [number[a] for a in sorted(code.has_counterpart) if a in number],
            "gaps": [[pattern, functions] for pattern, functions in sorted(gaps.items())],
        },
    }
