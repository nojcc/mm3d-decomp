#!/usr/bin/env python3
"""build.py: the project's static site and its progress badges, from committed files only.

    python3 tools/site/build.py              # writes build/site/
    python3 tools/site/build.py --out _site  # what pages.yml deploys

One source: every figure on the site and in the badges comes from the committed
progress/report.json (objdiff's report, made by tools/progress.sh), read once here
and formatted by the same functions, so the two cannot disagree. The history is the
same file at each commit that changed it (git log). Addresses and sizes come from
config/us/functions.csv and names from symbols/functions.csv, joined to the report by
name as tools/checks/text_coverage.py does.

Writes:
  index.html           the landing page: what the project is, progress, history, a treemap of the
                       code by source file, and the code in address order
  functions.html       every function in .text, searchable, with its status
  data/functions.json  the rows functions.html searches
  data/treemap.json    the treemap's leaves (source files, and functions in none yet) and their groups
  data/progress.json   the headline and the history, for anyone who wants the numbers
  badges/code.json     shields.io endpoint badges (https://shields.io/badges/endpoint-badge):
  badges/functions.json  the code decompiled, and functions matched out of all of them
  badges/code.svg, badges/functions.svg  the same two badges, drawn here
  style.css, site.js, functions.js
  views/               the code views: the call graph and the remaining work, drawn (tools/site/views.py)

Reads no game data and needs nothing outside the standard library.
"""

import argparse
import csv
import html
import json
import os
import shutil
import subprocess
import sys

import views

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HERE = os.path.dirname(os.path.abspath(__file__))
VERSION = "us"
REPORT = "progress/report.json"
CELL = 4096  # bytes of .text per square of the code map

DECOMPILED, NAMED, UNNAMED = 2, 1, 0


# ---- formatting: the site and the badge both use these ----


def pct(value):
    """A percentage as the site and the badge print it: 0.07%, 1.3%, 12.5%."""
    value = float(value)
    if value == 0:
        return "0%"
    if value < 1:
        return "%.2f%%" % value
    if value < 100:
        return "%d%%" % value if value == int(value) else "%.1f%%" % value
    return "100%"


def num(n):
    return "{:,}".format(int(n))


# ---- inputs ----


def category(report, cid):
    for c in report.get("categories", []):
        if c.get("id") == cid:
            return c
    return None


def headline(report):
    """The game's own code: the report's `game` category (tools/progress_categories.py), which
    leaves out ARM's runtime library and Nintendo's SDK; the whole report if it has none."""
    game = category(report, "game")
    m = game["measures"] if game else report["measures"]
    code = int(m.get("total_code", 0))
    done = int(m.get("matched_code", 0))
    return {
        "matched_code": done,
        "total_code": code,
        "matched_code_percent": 100.0 * done / code if code else 0.0,
        "matched_functions": int(m.get("matched_functions", 0)),
        "total_functions": int(m.get("total_functions", 0)),
        "source_files": sum(1 for u in report["units"] if (u.get("metadata") or {}).get("source_path")),
        "apart": [
            dict(name=c["name"], total_code=int(c["measures"].get("total_code", 0)))
            for c in report.get("categories", [])
            if c.get("id") != "game" and int(c["measures"].get("total_code", 0))
        ],
    }


def history(root):
    """The headline at every commit that changed the report, oldest first."""
    try:
        out = subprocess.run(
            ["git", "log", "--reverse", "--format=%H %cI %s", "--", REPORT],
            cwd=root,
            capture_output=True,
            text=True,
            check=True,
        ).stdout
    except (OSError, subprocess.CalledProcessError):
        return []
    points = []
    for line in out.splitlines():
        sha, date, subject = line.split(" ", 2)
        try:
            blob = subprocess.run(
                ["git", "show", "%s:%s" % (sha, REPORT)], cwd=root, capture_output=True, text=True, check=True
            ).stdout
            h = headline(json.loads(blob))
        except (subprocess.CalledProcessError, ValueError, KeyError):
            continue
        points.append(dict(commit=sha, date=date, subject=subject, **h))
    return points


def head_commit(root):
    r = subprocess.run(["git", "rev-parse", "HEAD"], cwd=root, capture_output=True, text=True)
    return r.stdout.strip() or None


def load_rows(root):
    rows = []
    with open(os.path.join(root, "config", VERSION, "functions.csv")) as f:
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


def load_names(root):
    with open(os.path.join(root, "symbols", "functions.csv")) as f:
        return {int(r["vaddr"], 16): r["name"] for r in csv.DictReader(f)}


def load_symbols(root):
    """address -> the report's name for a C++ function: its mangled name (tools/symbols.py)."""
    with open(os.path.join(root, "symbols", "functions.csv")) as f:
        return {int(r["vaddr"], 16): r["mangled"] for r in csv.DictReader(f) if r.get("mangled")}


def functions(report, rows, names, mangled=None):
    """Every func piece with its name, status and (if decompiled) its source file."""
    mangled = mangled or {}
    source = {}
    unit = {}
    for u in report["units"]:
        src = (u.get("metadata") or {}).get("source_path")
        for f in u.get("functions", []):
            if src:
                unit[f["name"]] = src
            if src and f.get("fuzzy_match_percent") == 100.0:
                source[f["name"]] = src
    out = []
    for r in rows:
        if r["kind"] != "func":
            continue
        name = names.get(r["address"])
        shown = name or "FUN_%08x" % r["address"]
        sym = mangled.get(r["address"], shown)
        if sym in source:
            status = DECOMPILED
        elif name:
            status = NAMED
        else:
            status = UNNAMED
        out.append(
            dict(
                address=r["address"],
                name=shown,
                code=r["code"],
                thumb=r["thumb"],
                status=status,
                source=source.get(sym),
                unit=unit.get(sym),
            )
        )
    return out


def code_map(rows, funcs, lo, hi):
    """Per CELL bytes of .text: (function code bytes, decompiled code bytes)."""
    n = (hi - lo + CELL - 1) // CELL
    total = [0] * n
    done = [0] * n
    decompiled = {f["address"] for f in funcs if f["status"] == DECOMPILED}
    for r in rows:
        if r["kind"] != "func":
            continue
        a, b = r["address"], r["address"] + r["code"]
        while a < b:
            i = (a - lo) // CELL
            end = min(b, lo + (i + 1) * CELL)
            total[i] += end - a
            if r["address"] in decompiled:
                done[i] += end - a
            a = end
    return [[lo + i * CELL, total[i], done[i]] for i in range(n)]


REGION = 0x20000  # unattributed code not in a source file is grouped by 128 KB of addresses


def counterpart_folder(path):
    """The folder of ours that a zeldaret file's code would go in: src/overlays/actors/ovl_En_Dg/z_en_dg.c is
    game/actors/En_Dg, src/code/z_actor.c is game, oot3d's src/game/actors/En_Kz/z_en_kz.cpp is
    game/actors/En_Kz."""
    parts = path.split("/")
    if len(parts) >= 4 and parts[0] == "src" and parts[1] == "overlays":
        return "game/%s/%s" % (parts[2], parts[3][4:] if parts[3].startswith("ovl_") else parts[3])
    if parts[:2] == ["src", "code"]:
        return "game"
    if parts[:2] == ["src", "game"]:
        return "/".join(["game"] + parts[2:-1])
    return None


def treemap_data(report, rows, names, mangled, root):
    """The treemap's leaves and their groups, for data/treemap.json.

    A unit with a source file is one leaf, in its folder (src/ left out). Code in no source file yet is one leaf
    per function, grouped where the evidence says it belongs: the folder of its mm or oot3d counterpart's file
    (config/us/candidates.csv, found pairings only), else the Grezzo source file its assert strings name
    (config/us/source_attribution.csv), as game/grezzo/<file>, else its category and 128 KB address region.
    Leaves are [group, label, code bytes, matched code bytes, address]; a label of null is FUN_<address>.
    The leaves must add up to the report's code: a leaf missed here would shrink the map unseen."""
    folder = {}
    with open(os.path.join(root, "config", VERSION, "candidates.csv")) as f:
        for r in csv.DictReader(f):
            if r.get("found") == "1" and r.get("file"):
                g = counterpart_folder(r["file"])
                if g:
                    folder[int(r["address"], 16)] = g
    path = os.path.join(root, "config", VERSION, "source_attribution.csv")
    if os.path.exists(path):
        with open(path) as f:
            for r in csv.DictReader(f):
                a = int(r["function"], 16)
                if a not in folder:
                    folder[a] = "game/grezzo/" + os.path.splitext(r["file"])[0]
    address = {}
    for r in rows:
        if r["kind"] == "func":
            a = r["address"]
            address[names.get(a) or "FUN_%08x" % a] = a
            if a in mangled:
                address[mangled[a]] = a
    groups, index, leaves = [], {}, []

    def group(g):
        if g not in index:
            index[g] = len(groups)
            groups.append(g)
        return index[g]

    for u in report["units"]:
        meta = u.get("metadata") or {}
        cat = (meta.get("progress_categories") or ["game"])[0]
        src = meta.get("source_path")
        if src:
            total = int(u.get("measures", {}).get("total_code", 0))
            if not total:
                continue
            stem = os.path.splitext(src)[0]
            stem = stem[4:] if stem.startswith("src/") else stem
            head, _, tail = stem.rpartition("/")
            leaves.append([group(head or cat), tail, total, int(u["measures"].get("matched_code", 0)), 0])
            continue
        for fn in u.get("functions", []):
            size = int(fn.get("size", 0))
            if not size:
                continue
            a = address.get(fn["name"])
            if a is None:
                raise ValueError("treemap: no address for %s" % fn["name"])
            g = folder.get(a) if cat == "game" else None
            if not g:
                lo = a - a % REGION
                g = "%s/not attributed/0x%06X" % (cat, lo)
            shown = names.get(a)
            leaves.append([group(g), shown if shown else None, size, 0, a])
    whole = int(report["measures"].get("total_code", 0))
    if sum(leaf[2] for leaf in leaves) != whole:
        raise ValueError(
            "treemap: the leaves add up to %d bytes of code, the report to %d" % (sum(x[2] for x in leaves), whole)
        )
    return {"groups": groups, "leaves": leaves}


# ---- outputs ----


def badges(h):
    """The README's two shields.io endpoint badges, as God Hand shows its own: the share of code
    decompiled, and functions matched out of all of them."""

    def badge(label, message):
        return {
            "schemaVersion": 1,
            "label": label,
            "message": message,
            "color": "blue",
            "cacheSeconds": 300,  # shields.io's minimum: a badge follows a push within about 5 minutes
        }

    return {
        "badges/code.json": badge("Code", pct(h["matched_code_percent"])),
        "badges/functions.json": badge(
            "Functions", "%s / %s" % (num(h["matched_functions"]), num(h["total_functions"]))
        ),
    }


# Advance widths of Verdana's characters, in thousandths of the font size: what the two badges' text needs.
BADGE_WIDTHS = dict(
    {c: 636 for c in "0123456789"},
    **{",": 364, ".": 364, "%": 1076, "/": 454, " ": 352, "C": 698, "F": 575, "c": 521, "d": 623, "e": 596},
    **{"i": 274, "n": 633, "o": 607, "s": 521, "t": 394, "u": 633},
)
BADGE_FONT = 11


def badge_text_width(text):
    return sum(BADGE_WIDTHS[c] for c in text) * BADGE_FONT / 1000


def badge_svg(label, message):
    """A badge in the size and look of GitHub's workflow badges: 20 high, 11 px text, a gradient on each half.
    textLength keeps the text inside its half where the reader's font is wider or narrower than Verdana."""
    lw, mw = badge_text_width(label), badge_text_width(message)
    left, right = round(lw + 11), round(mw + 8)

    def text(x, s, w):
        at = 'x="%d" textLength="%.1f"' % (x, w)
        s = html.escape(s)
        return '    <text %s y="15" fill="#010101" fill-opacity=".3" aria-hidden="true">%s</text>\n' % (
            at,
            s,
        ) + '    <text %s y="14" fill="#fff">%s</text>\n' % (at, s)

    return (
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="20" role="img" aria-labelledby="title">\n'
        % (left + right)
        + '  <title id="title">%s - %s</title>\n' % (html.escape(label), html.escape(message))
        + "  <defs>\n"
        + '    <linearGradient id="label" x2="0" y2="1"><stop stop-color="#444d56"/><stop offset="1" stop-color="#24292e"/></linearGradient>\n'
        + '    <linearGradient id="value" x2="0" y2="1"><stop stop-color="#2188ff"/><stop offset="1" stop-color="#0366d6"/></linearGradient>\n'
        + "  </defs>\n"
        + '  <path fill="url(#label)" d="M3 0h%dv20H3a3 3 0 0 1-3-3V3a3 3 0 0 1 3-3z"/>\n' % (left - 3)
        + '  <path fill="url(#value)" d="M%d 0h%da3 3 0 0 1 3 3v14a3 3 0 0 1-3 3h-%dz"/>\n'
        % (left, right - 3, right - 3)
        + '  <g font-family="\'DejaVu Sans\',Verdana,Geneva,sans-serif" font-size="%d">\n' % BADGE_FONT
        + text(6, label, lw)
        + text(left + 4, message, mw)
        + "  </g>\n</svg>\n"
    )


def page(title, body, repo, active, scripts=()):
    nav = [("index.html", "Progress"), ("functions.html", "Functions"), ("views/index.html", "Code views")]
    links = "".join(
        '<a href="%s"%s>%s</a>' % (href, ' aria-current="page"' if href == active else "", label) for href, label in nav
    )
    js = "".join('<script src="%s" defer></script>' % s for s in scripts)
    return """<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>%(title)s</title>
<meta name="description" content="Progress of the Majora's Mask 3D decompilation: the game's code rebuilt in C that compiles to the original bytes.">
<link rel="stylesheet" href="style.css">
%(js)s
</head>
<body>
<header class="site">
  <a class="brand" href="index.html">mm3d-decomp</a>
  <nav>%(links)s<a href="https://github.com/%(repo)s">GitHub</a></nav>
</header>
<main>
%(body)s
</main>
<footer class="site">
  <p>The project's own code and documentation are in the public domain
  (<a href="https://github.com/%(repo)s/blob/main/LICENSE">CC0 1.0</a>). <em>The Legend of Zelda: Majora's Mask 3D</em>,
  its code and its assets are copyright Nintendo and Grezzo; none of them are on this site or in the repository.
  This is an unofficial project, not affiliated with or endorsed by Nintendo or Grezzo.</p>
</footer>
</body>
</html>
""" % dict(title=html.escape(title), body=body, repo=html.escape(repo), links=links, js=js)


def chart_svg(points):
    """A line chart of code decompiled over the report's history; site.js adds the hover layer."""
    W, H, L, T, B = 720, 240, 56, 16, 32
    if not points:
        return '<p class="muted">No history yet.</p>'
    ys = [p["matched_code_percent"] for p in points]
    # The right margin only has to fit the end label (13px bold, about 8px a character) after its 10px gap.
    R = 10 + 8 * len(pct(ys[-1])) + 2
    top = nice_top(max(ys))
    n = len(points)

    def x(i):
        return L + (W - L - R) * (i / (n - 1) if n > 1 else 0.5)

    def y(v):
        return T + (H - T - B) * (1 - v / top)

    parts = ['<svg class="chart" viewBox="0 0 %d %d" role="img" aria-labelledby="chart-title">' % (W, H)]
    for k in range(5):
        v = top * k / 4
        parts.append(
            '<line class="grid%s" x1="%d" x2="%d" y1="%.1f" y2="%.1f"/>'
            % (" base" if k == 0 else "", L, W - R, y(v), y(v))
        )
        parts.append(
            '<text class="tick" x="%d" y="%.1f" text-anchor="end" dy="0.32em">%s</text>' % (L - 8, y(v), tick(v, top))
        )
    for i in sorted({0, n - 1}):
        anchor = "end" if i == n - 1 and n > 1 else "middle"
        parts.append(
            '<text class="tick" x="%.1f" y="%d" text-anchor="%s">%s</text>'
            % (x(i), H - 8, anchor, points[i]["date"][:10])
        )
    line = " ".join("%.1f,%.1f" % (x(i), y(v)) for i, v in enumerate(ys))
    area = "%.1f,%.1f %s %.1f,%.1f" % (x(0), y(0), line, x(n - 1), y(0))
    parts.append('<polygon class="area" points="%s"/>' % area)
    parts.append('<polyline class="line" points="%s"/>' % line)
    parts.append('<circle class="dot" cx="%.1f" cy="%.1f" r="4"/>' % (x(n - 1), y(ys[-1])))
    parts.append(
        '<text class="end-label" x="%.1f" y="%.1f" dy="0.32em">%s</text>' % (x(n - 1) + 10, y(ys[-1]), pct(ys[-1]))
    )
    parts.append('<line class="crosshair" x1="0" x2="0" y1="%d" y2="%d" visibility="hidden"/>' % (T, H - B))
    parts.append('<rect class="hit" x="%d" y="%d" width="%d" height="%d"/>' % (L, T, W - L - R, H - T - B))
    parts.append("</svg>")
    return "".join(parts)


def nice_top(v):
    """The smallest 1, 2, 2.5 or 5 times a power of ten at or above v (and above 0)."""
    if v <= 0:
        return 1.0
    p = 10.0 ** int(("%e" % v).split("e")[1])
    for m in (1, 2, 2.5, 5, 10):
        if m * p >= v * 1.0001:
            return m * p
    return 10 * p


def tick(v, top):
    if v == 0:
        return "0%"
    digits = max(0, -int(("%e" % (top / 4)).split("e")[1]))
    if top / 4 * 10**digits % 1:
        digits += 1
    return "%.*f%%" % (digits, v)


def map_svg(cells):
    cols, size, gap = 64, 10, 2
    rows = (len(cells) + cols - 1) // cols
    W, H = cols * (size + gap) - gap, rows * (size + gap) - gap
    parts = [
        '<svg class="codemap" viewBox="0 0 %d %d" role="img" aria-label="Map of the game\'s code, %d squares of 4 KB each">'
        % (W, H, len(cells))
    ]
    for i, (_addr, total, done) in enumerate(cells):
        share = done / total if total else 0
        level = 0 if done == 0 else min(4, 1 + int(share * 4 - 1e-9))
        parts.append(
            '<rect class="m%d" x="%d" y="%d" width="%d" height="%d" rx="2" data-i="%d"/>'
            % (level, (i % cols) * (size + gap), (i // cols) * (size + gap), size, size, i)
        )
    parts.append("</svg>")
    return "".join(parts)


def index_body(h, points, cells, leaves, repo):
    rows = "".join(
        '<tr><td>%s</td><td class=num>%s</td><td class=num>%s</td><td><a href="https://github.com/%s/commit/%s">%s</a></td></tr>'
        % (
            p["date"][:16].replace("T", " "),
            pct(p["matched_code_percent"]),
            num(p["matched_functions"]),
            html.escape(repo),
            p["commit"],
            html.escape(p["subject"]),
        )
        for p in reversed(points)
    )
    data = json.dumps(
        {
            "history": [
                {
                    "date": p["date"][:16].replace("T", " "),
                    "percent": pct(p["matched_code_percent"]),
                    "functions": num(p["matched_functions"]),
                    "bytes": num(p["matched_code"]),
                }
                for p in points
            ],
            "cells": cells,
        },
        separators=(",", ":"),
    )
    return """
<section class="intro">
  <p class="eyebrow">The Legend of Zelda: Majora's Mask 3D &middot; Nintendo 3DS</p>
  <h1>Rebuilding Majora's Mask 3D's code in C.</h1>
  <p class="lead">The game shipped as machine code only. This project writes C that, put through the
  same compiler Grezzo used, produces the very same bytes as the original game. Each function that
  does is <em>decompiled</em>: its code can now be read, understood and changed.</p>
</section>

<section class="card">
  <h2>Progress</h2>
  <p class="hero-figure">%(pct)s</p>
  <p class="hero-caption">of the game's code is decompiled</p>%(apart)s
  <div class="tiles">
    <div class="tile"><p class="label">Bytes of code decompiled</p><p class="value">%(mc)s</p><p class="sub">of %(tc)s</p></div>
    <div class="tile"><p class="label">Functions decompiled</p><p class="value">%(mf)s</p><p class="sub">of %(tf)s</p></div>
    <div class="tile"><p class="label">Source files</p><p class="value">%(sf)s</p><p class="sub">in <code>src/</code></p></div>
  </div>
</section>

<section class="card">
  <h2 id="chart-title">Code decompiled over time</h2>
  <p class="sub">Share of the game's code decompiled, at each update of the progress report.</p>
  <div class="chart-wrap">%(chart)s<div class="tooltip" hidden></div></div>
  <details><summary>Table</summary>
    <table><thead><tr><th>Date (UTC)</th><th class=num>Code</th><th class=num>Functions</th><th>Change</th></tr></thead>
    <tbody>%(rows)s</tbody></table>
  </details>
</section>

<section class="card">
  <h2>Map of the code</h2>
  <p class="sub">Each rectangle is a source file, sized by its bytes of code, or a function not in one yet. They are
  grouped by folder; a function not decompiled yet sits with the file its zeldaret counterpart or its assert strings
  point to, or else with its address region. Hover for details; click to list the functions.</p>
  <form class="treemap-filter" onsubmit="return false">
    <input type="search" id="tm-q" name="filter" placeholder="Filter, e.g.: 'camera &lt;70%% &gt;10kb'" autocomplete="off"
      aria-label="Filter the map">
  </form>
  <div class="treemap-wrap"><canvas class="treemap" role="img" aria-label="Treemap of the game's code, %(units)s rectangles"></canvas><canvas class="treemap-over" aria-hidden="true"></canvas><div class="tooltip" hidden></div></div>
  <ul class="legend">
    <li><span class="swatch tm-done"></span>Fully decompiled</li>
    <li><span class="swatch tm-part"></span>Partly decompiled (brighter is more)</li>
    <li><span class="swatch tm-none"></span>Not decompiled yet</li>
  </ul>

  <h3>By address</h3>
  <p class="sub">The same code in address order, %(cells)s squares of 4 KB each. The more of a square's code is decompiled, the stronger its blue.</p>
  <div class="chart-wrap small">%(map)s<div class="tooltip" hidden></div></div>
  <ul class="legend">
    <li><span class="swatch m0"></span>None</li>
    <li><span class="swatch m1"></span>Up to 25%%</li>
    <li><span class="swatch m2"></span>25 to 50%%</li>
    <li><span class="swatch m3"></span>50 to 75%%</li>
    <li><span class="swatch m4"></span>75 to 100%%</li>
  </ul>
  <p class="sub">Every function, with its address and status, is on the <a href="functions.html">functions page</a>.</p>
</section>

<section class="card prose">
  <h2>What this is</h2>
  <p>A decompilation turns a game's compiled machine code back into source code. This one is a
  <em>matching</em> decompilation: a function only counts when its C compiles, with the original
  compiler (ARM Compiler 5.04) and settings, to exactly the bytes in the retail game. That makes every
  line checkable. The project builds the game's code from the C and compares it with the original.</p>
  <p>Majora's Mask 3D shares its engine with Ocarina of Time 3D and descends from the Nintendo 64
  Majora's Mask, so the <a href="https://github.com/zeldaret">zeldaret</a> projects for those games
  are a large head start: a function they have already decompiled is often the same code here.</p>

  <h2>How progress is measured</h2>
  <p>Progress is the share of the game's code, in bytes, that is decompiled, measured by
  <a href="https://github.com/encounter/objdiff">objdiff</a>. Padding and data are left out, and so are the
  compiler's runtime library and Nintendo's SDK, which Grezzo did not write: they are counted apart. The figures on this
  page and in the project's badge all come from one file in the repository,
  <a href="https://github.com/%(repo)s/blob/main/progress/report.json"><code>progress/report.json</code></a>, so they always agree.</p>

  <h2>How to help</h2>
  <p>You need your own copy of the game (USA, version 1.1), and some C. The
  <a href="https://github.com/%(repo)s/blob/main/CONTRIBUTING.md">contributing guide</a> covers the setup and how
  to take a function from an address to matching C. The repository has no game files, and never will.</p>
</section>
<script type="application/json" id="site-data">%(data)s</script>
""" % dict(
        pct=pct(h["matched_code_percent"]),
        mf=num(h["matched_functions"]),
        tf=num(h["total_functions"]),
        mc=num(h["matched_code"]),
        tc=num(h["total_code"]),
        sf=num(h["source_files"]),
        apart=(
            '\n  <p class="sub">Counted apart, not in this figure: %s.</p>'
            % ", ".join("%s (%s bytes)" % (html.escape(c["name"]), num(c["total_code"])) for c in h["apart"])
            if h.get("apart")
            else ""
        ),
        chart=chart_svg(points),
        rows=rows,
        map=map_svg(cells),
        cells=num(len(cells)),
        units=num(leaves),
        repo=html.escape(repo),
        data=data.replace("</", "<\\/"),
    )


def functions_body(h, repo):
    return """
<section class="intro">
  <h1>Functions</h1>
  <p class="lead">All %(tf)s functions in the game's code, in address order. %(mf)s are decompiled.
  A <em>named</em> function has been identified but not yet written in C.</p>
</section>
<section class="card">
  <form class="filters" onsubmit="return false">
    <label>Search <input type="search" id="q" placeholder="Name or address, e.g. Actor_Kill or 22a4c8" autocomplete="off"></label>
    <label>Status <select id="status">
      <option value="">All</option>
      <option value="2">Decompiled</option>
      <option value="1">Named</option>
      <option value="0">Not yet named</option>
    </select></label>
    <label>Sort <select id="sort">
      <option value="address">Address</option>
      <option value="size">Size, largest first</option>
      <option value="name">Name</option>
    </select></label>
  </form>
  <p class="sub" id="scope" hidden>Showing&hellip; <a href="functions.html">Show all functions</a></p>
  <p class="sub" id="count" aria-live="polite">Loading&hellip;</p>
  <table class="functions">
    <thead><tr><th>Address</th><th>Name</th><th class="num">Size (bytes)</th><th>Status</th></tr></thead>
    <tbody id="rows"></tbody>
  </table>
  <p><button type="button" id="more" hidden>Show more</button></p>
  <noscript><p>The list needs JavaScript. The same data is in <a href="data/functions.json">data/functions.json</a>.</p></noscript>
</section>
<script type="application/json" id="site-data">%(data)s</script>
""" % dict(tf=num(h["total_functions"]), mf=num(h["matched_functions"]), data=json.dumps({"repo": repo}))


def build(out, root=ROOT, repo=None):
    repo = repo or os.environ.get("GITHUB_REPOSITORY") or "nojcc/mm3d-decomp"
    with open(os.path.join(root, REPORT)) as f:
        report = json.load(f)
    with open(os.path.join(root, "config", "versions.json")) as f:
        text = json.load(f)[VERSION]["text"]
    lo, hi = int(text["start"], 16), int(text["end"], 16)
    h = headline(report)
    rows = load_rows(root)
    funcs = functions(report, rows, load_names(root), load_symbols(root))
    points = history(root)
    committed = list(points)
    if not points or points[-1]["matched_code"] != h["matched_code"]:
        # an uncommitted report: show it as the latest point
        points.append(dict(commit="HEAD", date="(uncommitted)", subject="working tree", **h))
    cells = code_map(rows, funcs, lo, hi)
    tree = treemap_data(report, rows, load_names(root), load_symbols(root), root)

    if os.path.isdir(out):
        shutil.rmtree(out)
    os.makedirs(os.path.join(out, "data"))
    os.makedirs(os.path.join(out, "badges"))
    for name in ("style.css", "site.js", "functions.js"):
        shutil.copy(os.path.join(HERE, name), os.path.join(out, name))

    def write(name, text):
        with open(os.path.join(out, name), "w") as f:
            f.write(text)

    write(
        "index.html",
        page(
            "Majora's Mask 3D decompilation",
            index_body(h, points, cells, len(tree["leaves"]), repo),
            repo,
            "index.html",
            ["site.js"],
        ),
    )
    write(
        "functions.html",
        page(
            "Functions | Majora's Mask 3D decompilation",
            functions_body(h, repo),
            repo,
            "functions.html",
            ["functions.js"],
        ),
    )
    sources = sorted({f["source"] for f in funcs if f["source"]} | {f["unit"] for f in funcs if f["unit"]})
    index = {s: i for i, s in enumerate(sources)}
    write(
        "data/functions.json",
        json.dumps(
            {
                "columns": ["address", "name", "code", "thumb", "status", "source", "unit"],
                "sources": sources,
                "rows": [
                    [
                        f["address"],
                        f["name"],
                        f["code"],
                        int(f["thumb"]),
                        f["status"],
                        index[f["source"]] if f["source"] else -1,
                        index[f["unit"]] if f["unit"] else -1,
                    ]
                    for f in funcs
                ],
            },
            separators=(",", ":"),
        ),
    )
    write("data/treemap.json", json.dumps(tree, separators=(",", ":")))
    write("data/progress.json", json.dumps(dict(h, percent=pct(h["matched_code_percent"]), history=points), indent=1))
    for name, b in badges(h).items():
        write(name, json.dumps(b, indent=1))
        write(name.replace(".json", ".svg"), badge_svg(b["label"], b["message"]))
    write(".nojekyll", "")
    views.write(out, root, committed, repo, head_commit(root))
    return h, funcs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "site"))
    ap.add_argument("--repo", help="owner/name for links (default: $GITHUB_REPOSITORY)")
    args = ap.parse_args()
    for p in (REPORT, "config/%s/functions.csv" % VERSION, "symbols/functions.csv", "config/versions.json"):
        if not os.path.exists(os.path.join(ROOT, p)):
            print("site: %s is absent" % p)
            return 77
    h, funcs = build(args.out, repo=args.repo)
    print(
        "site: %s decompiled, %d of %d functions; written to %s"
        % (pct(h["matched_code_percent"]), h["matched_functions"], h["total_functions"], os.path.relpath(args.out))
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
