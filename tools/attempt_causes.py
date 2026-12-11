#!/usr/bin/env python3
"""attempt_causes.py: why the open functions in config/us/match_attempts.csv are still open.

Each function's last logged attempt that is a skip or a near miss is put under one cause, the first in CAUSES
whose pattern its reason matches (case ignored), or "unclassified". The patterns read the words the attempts
log uses (CONTRIBUTING section 4); a reason that names two causes counts under the first in this order, so
the order puts the more specific cause first.

  python3 tools/attempt_causes.py              the tally for skips and for near misses
  python3 tools/attempt_causes.py --list CAUSE every open function under one cause (unclassified included)
  python3 tools/attempt_causes.py --groups [N] open near misses grouped by a callee, struct field or inlined
                                               helper that at least N (default 3) of their reasons name

The groups read the game's calls (config/us/functions.csv, orig/us/code.bin, symbols/functions.csv): a group
is a function the near misses call, or a name their reasons give, kept when at least N reasons name it.
"""

import argparse
import collections
import csv
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

# (cause, pattern), first match wins.
CAUSES = [
    (
        "wrong or unconfirmed counterpart",
        r"counterpart|mislabel|wrong address|not on the list|a copy of|second copy"
        r"|already (placed|matched)|not [\w ]{0,30}'s\b|candidate names|is not mm's|lookalike|look-alike|the list's"
        r"|mid-function|same shape|same-shaped|-shaped|shape of|not this function|wrong pairing|identical copy"
        r"|not [a-z]\w+_\w+:",
    ),
    ("matches only with a form the rules exclude", r"steer|alias|fake|rules? excludes?|ruled|judge whether"),
    ("Vec3f passed or returned by value", r"vec3f.{0,20}(return|by value|passed)|by.value|hidden return"),
    (
        "earlier unit data or COMDAT not placed",
        r"earlier.{0,30}data|placed first|data placement|comdat|__sti"
        r"|init_array|data must be defined|must come from c|\.data from c|statics before|\.constdata|\.bss"
        r"|sits? 0x|reach(es)? \w+ as \w+ - \d|addresses each .{0,30}data",
    ),
    (
        "struct layout, table or callee not in the tree yet",
        r"not (yet )?(declared|ported|located|known|settled)"
        r"|layout (is )?not|no \w+ struct|has no fields|not in include|needs? [\w ]{0,30}(not yet|table)|not yet (defined"
        r"|mapped|placed)|header (lacks|has none)|unmapped|no [\w_]+ unit|past the tree",
    ),
    ("MM3D model or virtual call", r"virtual|vtable|blx r\d|model setup|draws mm3d|mm3d's model|zar|cmab|skeleton"),
    (
        "MM3D's code built differently from mm's",
        r"mm3d.{0,25}(body|version|replaces|differs|restructur|moves|adds"
        r"|form)|differs? (in shape|from mm)|calls differ|structural|restructur|does not apply|not mm's|mm has no"
        r"|no counterpart|are gone|is gone|mm does not have|then calls|forwarder|waits for \d+, not|reworks|, not msgctx",
    ),
    ("integer held in a VFP register", r"int-vfp|integer .{0,20}vfp|in s16 .{0,30}(life|integer)|vfp-held"),
    ("float struct copied through VFP", r"struct-vfp|vldm|vstm|vldmia|vstmia"),
    ("float copied through a core register", r"core.copy|core register|copyf32|ldr/str|via s\d+ where game uses r"),
    ("player loaded through the 0x20DC pool literal", r"0x20dc"),
    ("playSpeed or skelAnime base held", r"playspeed|skelanime\+?\s*(base|0x)|hoisted skelanime"),
    ("held or hoisted base register", r"hoist|base register|kept .{0,30}base|\bbase\b"),
    (
        "register allocation",
        r"register|regalloc|allocat|swapped|swap|r\d+/r\d+|s\d+/s\d+|in r\d+ where|into r\d+"
        r"|copies (play|self|this) to r\d|\bkeeps?\b.{0,40}\b[rs]\d+\b|\bkept in [rs]\d|\bholds? .{0,30}\b[rs]\d+\b"
        r"|re-?materiali|\b[rs]\d+ vs [rs]\d+|rotation|lands in r\d|moved to r\d|\bin s\d+ (and|where)"
        r"|(through|from|in|to|stays in|goes to|uses) r\d+\b|\bstr[bh]? .{0,20}r\d",
    ),
    ("inlining differs", r"inlin"),
    (
        "instruction scheduling or store order",
        r"schedul|store order|order differs|stores? .{0,30}(first|after|before"
        r"|order)|loads? .{0,30}(first|after|before)|operand order|order of|in another order|the other way"
        r"|arg(ument)? (setup )?order|mov order|setup order|reorder",
    ),
    (
        "NOP or literal pool difference",
        r"\bnop\b|literal|pool|unlinked|guard words?|address (formed|twice)|address .{0,20}twice",
    ),
    ("control flow or tail merging", r"control flow|tail (merg|fold)|switch tail|block (order|layout)"),
    ("stack frame size or layout", r"\bframe\b"),
    ("condition or compare form", r"compare|range check|cmp|branch|condition|tst|test"),
    ("permuter found no natural form", r"permuter"),
    (
        "too large or out of time",
        r"too large|over \d ?kb|\d+ ?b, not|\d+ bytes,|budget|out of time|not retried"
        r"|time.?box|not attempted|not tried|not reattempted|run stopped|no c written",
    ),
    ("unidentified MM3D function or field", r"unidentified|unknown|not identified|unnamed|no name"),
]
UNCLASSIFIED = "unclassified"


def open_functions(path=None):
    """{address: row}: each function's last row, kept when it is a skip or a near miss."""
    last = {}
    with open(path or os.path.join(ROOT, "config", "us", "match_attempts.csv")) as f:
        for r in csv.DictReader(f):
            last[r["address"]] = r
    return {a: r for a, r in last.items() if r["outcome"] in ("skipped", "near_miss")}


# Notes on what a near miss already does right: the CopyF32 sites it uses, a counterpart it confirmed. Not causes.
DONE = re.compile(
    r"(would )?uses? copyf32 \([^)]*\)|copyf32 (x ?\d|for [\w. /,]+|\(\d[^)]*\))|counterpart (confirmed|check(ed)?:?)"
    r"|(model setup|the model) (is )?not the blocker"
)
# Where a reason says what is left, the cause is there.
FOCUS = re.compile(
    r"\b(left|remaining|remains|only difference|only off|known blocker|blocker|differs only)\b[^:;,.]*[:;,.]?"
)


def cause(reason):
    t = DONE.sub(" ", reason.lower())
    parts = []
    m = list(FOCUS.finditer(t))
    if m:
        parts.append(t[m[-1].start() :])
    parts.append(t)
    for part in parts:
        for name, pat in CAUSES:
            if re.search(pat, part):
                return name
    return UNCLASSIFIED


def tally(rows):
    out = {"skipped": collections.Counter(), "near_miss": collections.Counter()}
    for r in rows.values():
        out[r["outcome"]][cause(r["reason"])] += 1
    return out


def groups(rows, least):
    sys.path.insert(0, HERE)
    import callgraph

    import symbols

    with open(os.path.join(ROOT, "orig", "us", "code.bin"), "rb") as f:
        code = f.read()
    table = {r["address"]: r for r in callgraph.load_table()}
    names = {r["vaddr"]: r["name"] for r in symbols.load()}
    known = set(names.values())
    members = collections.defaultdict(set)
    for a, r in rows.items():
        if r["outcome"] != "near_miss":
            continue
        reason = r["reason"]
        t = table.get(int(a, 16))
        called = set()
        if t and not t["thumb"]:
            called = {names.get(x, "") for k, x in callgraph._arm_targets(code, t["address"], t["code"]) if k == "call"}
        named = set(re.findall(r"\b([A-Za-z][A-Za-z0-9]*_[A-Za-z0-9_]+|[a-z][A-Za-z0-9]*\.[A-Za-z_][\w.]*)\b", reason))
        named.discard(r["name"])
        named.discard("NON_MATCHING")
        for n in named:
            if n in called or not n.startswith(("FUN_", "func_")) or n in known:
                members[n].add(a)
    return sorted(
        ((len(v), k, sorted(rows[a]["name"] for a in v)) for k, v in members.items() if len(v) >= least), reverse=True
    )


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--list", metavar="CAUSE")
    ap.add_argument("--groups", nargs="?", type=int, const=3, metavar="N")
    args = ap.parse_args()
    rows = open_functions()
    if args.groups:
        for n, k, v in groups(rows, args.groups):
            print("%4d  %-32s %s" % (n, k, " ".join(v)))
        return 0
    if args.list:
        for a, r in sorted(rows.items()):
            if cause(r["reason"]) == args.list:
                print("%s %-9s %-40s %s" % (a, r["outcome"], r["name"], r["reason"][:140]))
        return 0
    t = tally(rows)
    for outcome, label in (("skipped", "skips"), ("near_miss", "near misses")):
        print("%s: %d" % (label, sum(t[outcome].values())))
        for k, v in t[outcome].most_common():
            print("  %4d  %s" % (v, k))
    return 0


if __name__ == "__main__":
    sys.exit(main())
