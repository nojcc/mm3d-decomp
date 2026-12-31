#!/usr/bin/env python3
"""build.py: the project site's data and the README's progress badges, from committed files only.

    python3 tools/site/build.py              # writes into site/, which `npm run build` there then reads
    python3 tools/site/build.py --out DIR

One source: every figure on the site and in the badges comes from the committed progress/report.json (objdiff's
report, made by tools/progress.sh) and the tables tools write beside it in config/us/ (function_table.py), so they
cannot disagree. The history is the same report at each commit that changed it (history.py).

Writes:
  generated/site.json        the repository, the commit, the headline and the history
  generated/functions.json   every function in .text; metrics.json, calls.json and evidence.json go with it
  public/data/progress.json  the headline and the history, for anyone who wants the numbers
  public/badges/code.svg     the README's progress badges: the code decompiled, and functions matched out of all
  public/badges/functions.svg

Reads no game data and needs nothing outside the standard library.
"""

import argparse
import html
import json
import os
import sys

import function_table
from history import REPORT, head_commit, headline, history

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CACHE = os.path.join("build", "site_history.json")


# ---- formatting ----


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


# ---- badges ----


def badges(h):
    """The README's two progress badges: the share of code decompiled, and functions matched out of
    all of them."""
    return {
        "badges/code.svg": badge_svg("Code", pct(h["matched_code_percent"])),
        "badges/functions.svg": badge_svg(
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


# ---- output ----


def build(out, root=ROOT, repo=None):
    """Write the data and the badges under out; returns the headline."""
    repo = repo or os.environ.get("GITHUB_REPOSITORY") or "nojcc/mm3d-decomp"
    with open(os.path.join(root, REPORT)) as f:
        report = json.load(f)
    now = headline(report)
    points = history(root, os.path.join(root, CACHE))
    if not points or points[-1]["matched_code"] != now["matched_code"]:
        # an uncommitted report: show it as the latest point
        points.append(dict(now, commit=None, date=None, subject="Not committed yet"))

    def write(name, text):
        path = os.path.join(out, *name.split("/"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w") as f:
            f.write(text)

    def data(name, value):
        write(name, json.dumps(value, separators=(",", ":")))

    data("generated/site.json", dict(repo=repo, commit=head_commit(root), headline=now, history=points))
    for name, table in function_table.tables(function_table.FunctionTable(root, report)).items():
        data("generated/" + name, table)
    data("public/data/progress.json", dict(now, percent=pct(now["matched_code_percent"]), history=points))
    for name, svg in badges(now).items():
        write("public/" + name, svg)
    return now


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", default=os.path.join(ROOT, "site"))
    ap.add_argument("--repo", help="owner/name for links (default: $GITHUB_REPOSITORY)")
    args = ap.parse_args()
    if not os.path.exists(os.path.join(ROOT, REPORT)):
        print("site: %s is absent" % REPORT)
        return 77
    h = build(args.out, repo=args.repo)
    print(
        "site: %s decompiled, %d of %d functions; data written to %s"
        % (pct(h["matched_code_percent"]), h["matched_functions"], h["total_functions"], os.path.relpath(args.out))
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
