"""views.py: the site's code views (views/ on the site), pages that draw the game's call graph and what is left to match.

build.py calls write() on every build, so the pages always show the commit they were built from. Everything comes from
committed files: the calls from config/us/call_graph.csv (tools/callgraph.py), the functions, their categories, what is
matched and what was tried from the tables beside it, names from symbols/functions.csv, and the history from build.py.
Names, addresses, sizes and calls only: no game data.

The markup and scripts are in tools/site/views/. A page's script reads one of two objects:
  data/graph.js  D: one entry per function in address order (address, name, code size, callers, height, status, file,
                 callees), and the files and their groups
  data/work.js   X: the history, a row per day, and the unmatched code in pools and by function size
"""

import bisect
import collections
import csv
import datetime
import html
import json
import os
import re
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCES = os.path.join(HERE, "views")
sys.path.insert(0, os.path.dirname(HERE))
import attempt_causes  # noqa: E402
import callgraph  # noqa: E402

GRAPH_PAGES = [
    ("explorer", "Call graph explorer"),
    ("pyramid", "The pyramid"),
    ("deps", "File dependency map"),
    ("scatter", "Size vs callers"),
    ("treemap", "Where the remaining work is"),
]
WORK_PAGES = [("progress", "Progress over time"), ("pools", "Remaining work by pool")]
GROUPS = ["engine", "actors", "effects", "grezzo", "unsorted", "unattributed", "runtime", "sdk"]
REGION = 0x80000  # code in no file yet is grouped by 512 KB of addresses
MATCHED, NEAR, UNTRIED, SKIPPED = range(4)
LARGE = 1024
MOST_CALLED = 10  # callers that make an untried function under LARGE bytes stand out
COMPILER_GAPS = {
    "float copied through a core register",
    "float struct copied through VFP",
    "integer held in a VFP register",
    "Vec3f passed or returned by value",
}
POOLS = [
    "Not tried, called from 10 or more places",
    "Not tried, with a counterpart",
    "Not tried, no counterpart",
    "Open near misses",
    "Skipped",
    "Blocked by a compiler gap",
    "Runtime and SDK",
]
BANDS = [
    (1, 32, "under 32 B"),
    (32, 64, "32 to 63 B"),
    (64, 128, "64 to 127 B"),
    (128, 256, "128 to 255 B"),
    (256, 512, "256 to 511 B"),
    (512, LARGE, "512 B to 1 KB"),
    (LARGE, 1 << 30, "1 KB or more"),
]


# ---- the call graph ----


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


# ---- the project's tables ----


def file_key(unit):
    """A source file as the views name it: src/ and a split file's number left out."""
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


class Code:
    """What the committed tables say about every function in .text."""

    def __init__(self, root):
        def rows(*path):
            with open(os.path.join(root, *path)) as f:
                return list(csv.DictReader(f))

        def table(name):
            return rows("config", "us", name)

        self.size = {int(r["address"], 16): int(r["code"]) for r in table("functions.csv") if r["kind"] == "func"}
        self.addresses = sorted(self.size)
        self.names = {int(r["vaddr"], 16): r["name"] for r in rows("symbols", "functions.csv")}
        self.category = {int(r["address"], 16): r["category"] for r in table("progress_categories.csv")}
        self.unit = {int(r["address"], 16): file_key(r["unit"]) for r in table("matched.csv")}
        self.last = {int(r["address"], 16): r for r in table("match_attempts.csv")}  # each function's latest row
        self.counterpart = {
            int(r["address"], 16): counterpart_file(r["file"]) for r in table("candidates.csv") if r["found"] == "1"
        }
        self.asserted = {}
        for r in table("source_attribution.csv"):
            name = "game/grezzo/" + os.path.splitext(r["file"])[0]
            self.asserted.setdefault(int(r["function"], 16), name)
        # A function the table no longer has (its row was split or merged) is left out.
        graph = callgraph.load_calls(os.path.join(root, "config", "us", "call_graph.csv"))
        self.calls = {a: [t for t in ts if t in self.size] for a, ts in graph.items() if a in self.size}
        self.callers = collections.Counter(t for ts in self.calls.values() for t in ts)
        self.height = heights(self.addresses, self.calls)
        # Matched functions in named files, in address order: a function between two of one file is in that file.
        self.placed = sorted(a for a, u in self.unit.items() if not u.startswith("game/unsorted/"))

    def is_game(self, a):
        return self.category.get(a, "game") == "game"

    def status(self, a):
        if a in self.unit:
            return MATCHED
        if a not in self.last:
            return UNTRIED
        return NEAR if self.last[a]["outcome"] in ("near_miss", "match") else SKIPPED

    def most_called(self, a):
        return self.is_game(a) and self.status(a) == UNTRIED and self.size[a] < LARGE and self.callers[a] >= MOST_CALLED

    def between(self, a):
        """The actor or effect file of the matched functions on both sides of this one, if it is one file."""
        i = bisect.bisect_left(self.placed, a)
        if 0 < i < len(self.placed):
            before, after = self.unit[self.placed[i - 1]], self.unit[self.placed[i]]
            if before == after and after.startswith(("game/actors/", "game/effects/", "game/fbdemos/")):
                return after
        return None

    def file(self, a):
        """The file a function is in, or belongs in by its evidence; an actor's folder counts as one file."""
        f = self.unit.get(a)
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


def graph_data(code):
    """D, for the call graph pages."""
    number = {a: i for i, a in enumerate(code.addresses)}
    files, index, columns = [], {}, collections.defaultdict(list)
    for a in code.addresses:
        name = code.file(a)
        if name not in index:
            index[name] = len(files)
            files.append([name, GROUPS.index(code.group(a, name))])
        row = dict(a=a, n=code.names.get(a), s=code.size[a], f=code.callers[a], h=code.height[a], st=code.status(a))
        row.update(rt=int(not code.is_game(a)), k=index[name], c=int(code.most_called(a)))
        row.update(e=[number[t] for t in code.calls.get(a, ())])
        for k, v in row.items():
            columns[k].append(v)
    return dict(columns, files=files, groups=GROUPS)


# ---- progress and the remaining work ----


def days(points):
    """[day, bytes added, functions added, bytes after, functions after] for every calendar day of the history."""
    last = {}
    for p in points:
        last[p["date"][:10]] = (p["matched_code"], p["matched_functions"])
    if not last:
        return []
    day, end = (datetime.date.fromisoformat(d) for d in (min(last), max(last)))
    out, before = [], (0, 0)
    while day <= end:
        after = last.get(day.isoformat(), before)
        out.append([day.isoformat(), after[0] - before[0], after[1] - before[1], after[0], after[1]])
        before = after
        day += datetime.timedelta(days=1)
    return out


def pool(code, a):
    """(pool, part of it) for an unmatched function: the one pool it is counted in."""
    if not code.is_game(a):
        return "Runtime and SDK", {"sdk": "SDK", "runtime": "Runtime"}.get(code.category[a], code.category[a])
    row = code.last.get(a)
    if not row:
        if code.most_called(a):
            return POOLS[0], ""
        size = "1 KB or more" if code.size[a] >= LARGE else "under 1 KB"
        return POOLS[1 if a in code.counterpart else 2], size
    if row["outcome"] == "match":
        return "Open near misses", "matched once, not in the build now"
    cause = attempt_causes.cause(row["reason"])
    if cause in COMPILER_GAPS:
        return "Blocked by a compiler gap", cause
    return ("Open near misses" if row["outcome"] == "near_miss" else "Skipped"), cause


def work_data(code, points):
    """X, for the progress and pools pages. points is build.py's history(), committed points only."""
    members = {p: collections.defaultdict(list) for p in POOLS}
    left = [a for a in code.addresses if code.status(a) != MATCHED]
    for a in left:
        p, part = pool(code, a)
        members[p][part].append(code.size[a])
    pools = []
    for p in POOLS:
        sizes = [s for part in members[p].values() for s in part]
        large = [s for s in sizes if s >= LARGE]
        parts = [[name, len(ss), sum(ss)] for name, ss in members[p].items() if name]
        pools.append(
            dict(
                pool=p,
                n=len(sizes),
                b=sum(sizes),
                big=len(large),
                bigb=sum(large),
                subs=sorted(parts, key=lambda s: -s[2]),
            )
        )
    untried = [s for part in members["Not tried, no counterpart"].values() for s in part]
    matched = [code.size[a] for a in code.addresses if code.status(a) == MATCHED]
    bands = []
    for lo, hi, name in BANDS:
        row = [name]
        for sizes in (untried, matched, [code.size[a] for a in left]):
            inside = [s for s in sizes if lo <= s < hi]
            row += [len(inside), sum(inside)]
        bands.append(row)
    return dict(
        pts=[[p["date"], p["matched_code"], p["matched_functions"]] for p in points],
        total=points[-1]["total_code"] if points else 0,
        days=days(points),
        pools=pools,
        left=sum(code.size[a] for a in left),
        sz=bands,
    )


# ---- pages ----


def num(n):
    return "{:,}".format(int(n))


def megabytes(b):
    return "%.2f MB" % (b / 1e6) if b >= 1e6 else "%.1f kB" % (b / 1e3)


def percent(part, whole):
    return "%.0f%%" % (100.0 * part / whole if whole else 0)


def cards(code, graph, work):
    """(page, what it shows, what stands out in the current data) for the views' index."""
    size, height, n = code.size, code.height, len(code.addresses)
    uncalled = sum(1 for a in code.addresses if not code.callers[a])
    game = [a for a in code.addresses if code.is_game(a)]
    by_height = collections.Counter()
    count = collections.Counter()
    for a in game:
        by_height[height[a]] += size[a]
        count[height[a]] += 1
    top = max(range(max(by_height) + 1), key=lambda h: sum(by_height[h + i] for i in range(3)))
    crossing = to_engine = to_unattributed = 0
    group = [GROUPS[graph["files"][k][1]] for k in graph["k"]]
    for i, targets in enumerate(graph["e"]):
        if group[i] != "actors":
            continue
        for t in targets:
            crossing += group[t] == "actors" and graph["k"][t] != graph["k"][i]
            to_engine += group[t] == "engine"
            to_unattributed += group[t] == "unattributed"
    ringed = [a for a in code.addresses if code.most_called(a)]
    unmatched = [i for i, s in enumerate(graph["st"]) if s != MATCHED]
    homeless = sum(graph["s"][i] for i in unmatched if group[i] == "unattributed")
    best = max(work["days"], key=lambda d: d[1], default=None)
    none = next(p for p in work["pools"] if p["pool"] == "Not tried, no counterpart")
    return [
        (
            "explorer",
            "Search a function and see who calls it and what it calls, up to three levels each way, coloured by status "
            "and sized by bytes. Click any node to move to it.",
            "%s of %s functions have no direct caller. They are reached through tables: actor profiles, vtables and "
            "function pointers. The explorer can't show those links, so an actor's Init or Update shows no callers."
            % (num(uncalled), num(n)),
        ),
        (
            "pyramid",
            "Every function by call-graph height (0 = a leaf that calls nothing), split by status, by bytes and by count.",
            "Heights %d to %d hold %s functions and %s, %s of the game's code; the leaves hold %s. Height mostly measures "
            "what a function calls, not how hard it is to match."
            % (
                top,
                top + 2,
                num(sum(count[top + i] for i in range(3))),
                megabytes(sum(by_height[top + i] for i in range(3))),
                percent(sum(by_height[top + i] for i in range(3)), sum(by_height.values())),
                megabytes(by_height[0]),
            ),
        ),
        (
            "deps",
            "Source files packed into their groups (engine files, actors, effects, Grezzo classes, unsorted, game code "
            "not in any file yet, runtime, SDK), with lines for calls between files, or the same by group. A table below "
            "it counts calls between groups.",
            "%s calls cross from one actor's files into another's. Actors make %s calls into the named engine files and "
            "%s into code not in any file yet." % (num(crossing), num(to_engine), num(to_unattributed)),
        ),
        (
            "scatter",
            "Every function as a point: bytes of code across, callers up, both on log scales. Click a point to open it "
            "in the explorer.",
            "%s functions (%s bytes) are ringed: under 1 KB, called from %d or more places and not tried yet. They are "
            "listed below the chart." % (num(len(ringed)), num(sum(size[a] for a in ringed)), MOST_CALLED),
        ),
        (
            "treemap",
            "Every unmatched function, sized by bytes, nested by group and layer (or layer and group), coloured by layer "
            "or by status. Click a function to open it in the explorer.",
            "%s of code is unmatched, and %s of it is in no source file yet."
            % (megabytes(work["left"]), percent(homeless, work["left"])),
        ),
        (
            "progress",
            "Bytes and functions matched, cumulative and day by day.",
            "The most code matched in one day is %s bytes, in %s functions, on %s."
            % (num(best[1]), num(best[2]), best[0])
            if best
            else "No history yet.",
        ),
        (
            "pools",
            "Every unmatched function in one pool: untried code, near misses by cause, skips and compiler gaps, runtime "
            "and SDK.",
            "Untried code with no counterpart holds %s, %s of what is left."
            % (megabytes(none["b"]), percent(none["b"], work["left"])),
        ),
    ]


def page(name, title, body, repo, scripts=()):
    nav = "".join(
        '<a href="%s.html"%s>%s</a>' % (p, ' class="on"' if p == name else "", html.escape(t))
        for p, t in [("index", "Index")] + GRAPH_PAGES + WORK_PAGES
    )
    return """<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>%(title)s | MM3D code views</title>
<link rel="stylesheet" href="views.css">
</head>
<body>
<nav><b>MM3D code views</b>%(nav)s<a href="../index.html">Project site</a></nav>
<main>
%(body)s
</main>
<footer>Unofficial project, not affiliated with or endorsed by Nintendo or Grezzo.
<a href="https://github.com/%(repo)s">GitHub</a></footer>
%(scripts)s
</body>
</html>
""" % dict(
        title=html.escape(title),
        nav=nav,
        body=body,
        repo=html.escape(repo),
        scripts="\n".join('<script src="%s"></script>' % html.escape(s) for s in scripts),
    )


def index_body(code, graph, work, points, repo):
    titles = dict(GRAPH_PAGES + WORK_PAGES)
    at = ""
    if points:
        sha = points[-1]["built"]
        at = ' at commit <a href="https://github.com/%s/commit/%s">%s</a>' % (html.escape(repo), sha, sha[:7])
    intro = (
        '<h1>MM3D code views</h1>\n<p class="sub">%d views of the game\'s code, built from the call graph in its machine '
        "code and the project's tables%s. Names, addresses and sizes only. %s functions, %s direct calls.</p>\n"
        % (len(titles), at, num(len(code.addresses)), num(sum(map(len, graph["e"]))))
    )
    return intro + "\n".join(
        '<div class="card"><h2><a href="%s.html">%s</a></h2>\n<p>%s</p>\n<p class="note">%s</p></div>'
        % (name, html.escape(titles[name]), html.escape(what), html.escape(noticed))
        for name, what, noticed in cards(code, graph, work)
    )


def write(out, root, points, repo, commit=None):
    """Write the pages to out/views/. points is build.py's history(); commit is the one the site is built from."""
    out = os.path.join(out, "views")
    os.makedirs(os.path.join(out, "data"))
    code = Code(root)
    graph = graph_data(code)
    work = work_data(code, points)
    points = [dict(p, built=commit or p["commit"]) for p in points]
    tag = "?v=" + points[-1]["built"][:12] if points else ""  # a new build is never drawn with cached older data

    def source(name):
        with open(os.path.join(SOURCES, name)) as f:
            return f.read()

    def put(name, text):
        with open(os.path.join(out, name), "w") as f:
            f.write(text)

    for name in os.listdir(SOURCES):
        if name.endswith((".js", ".css")):
            shutil.copy(os.path.join(SOURCES, name), os.path.join(out, name))
    for name, variable, data in (("graph", "D", graph), ("work", "X", work)):
        put("data/%s.js" % name, "const %s=%s;\n" % (variable, json.dumps(data, separators=(",", ":"))))
    for pages, scripts in ((GRAPH_PAGES, ["data/graph.js", "graph.js"]), (WORK_PAGES, ["data/work.js", "work.js"])):
        for name, title in pages:
            put(
                name + ".html",
                page(name, title, source(name + ".html"), repo, [s + tag for s in scripts + [name + ".js"]]),
            )
    put("index.html", page("index", "Index", index_body(code, graph, work, points, repo), repo))
