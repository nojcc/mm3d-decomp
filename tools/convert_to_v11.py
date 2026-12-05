#!/usr/bin/env python3
"""convert_to_v11.py: rewrite the repository's USA 1.0 addresses as USA 1.1 addresses.

Uses tools/version_map.py. Rewrites, in place:
  symbols/functions.csv   every vaddr
  include/z3D*.h          addresses in comments, and *_VTABLE defines
  docs/**/*.md, README.md, CONTRIBUTING.md, src/README.md
                          every 0x/FUN_/DAT_/func_/fn_0x token in the image's range

An address that cannot be mapped with confidence is left as it is and marked
"(1.0)" right after it, so nothing is silently wrong. Every change is listed in
build/decomp/convert_to_v11.log for review.

Files that are recorded 1.0 analysis output (docs/code_layout.md,
docs/source_file_attribution.md) are skipped and labelled as 1.0 instead; they are
regenerated from 1.1 later.

Usage: python3 tools/convert_to_v11.py [--dry-run]
"""

import argparse
import csv
import io
import os
import pathlib
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import version_map as vmod  # noqa: E402

REPO = pathlib.Path(vmod.REPO)
LO, HI = 0x100000, 0x800000
# In-range numbers that are not addresses.
NOT_ADDRESSES = {
    0x100000,
    0x5B1000,
    0x51D000,
    0x120000,
    0x700000,  # save-field values (docs/hud.md)
    0x600000,
    0x7FFFFF,
}  # a memory-range bound (docs/frame.md)
TOKEN = re.compile(r"(?<![0-9A-Za-z_])(0x|FUN_|DAT_|func_|fn_0x|LAB_)([0-9A-Fa-f]{6,8})\b")
SKIP_FILES = {"docs/code_layout.md", "docs/source_file_attribution.md"}
# Lines that already give 1.1 addresses.
ALREADY_V11 = re.compile(r"Rev 1|USA 1\.1|1\.1 dump")

log = []


def convert_token(vm, m, where):
    prefix, digits = m.group(1), m.group(2)
    v = int(digits, 16)
    if not (LO <= v < HI) or v in NOT_ADDRESSES:
        return m.group(0)
    new, how = vm.to_v11(v)
    if new is None:
        log.append("%s: %s%s KEPT (%s)" % (where, prefix, digits, how))
        return m.group(0) + " (1.0)"
    width = len(digits)
    # keep the original's letter case; digits-only tokens follow the prefix's habit
    lower = any(c in "abcdef" for c in digits) or (
        not any(c in "ABCDEF" for c in digits) and prefix in ("FUN_", "DAT_", "LAB_", "func_", "fn_0x")
    )
    text = ("%0*x" if lower else "%0*X") % (width, new)
    if new != v:
        log.append("%s: %s%s -> %s%s (%s)" % (where, prefix, digits, prefix, text, how))
    return prefix + text


def convert_text(vm, text, path, only_comments=False):
    out = []
    for n, line in enumerate(text.splitlines(keepends=True), 1):
        where = "%s:%d" % (path, n)
        if ALREADY_V11.search(line):
            out.append(line)
            continue
        if only_comments:
            if re.match(r"\s*#define \w+_VTABLE\b", line):
                line = TOKEN.sub(lambda m, where=where: convert_token(vm, m, where), line)
            elif "//" in line:
                code, _, comment = line.partition("//")
                line = code + "//" + TOKEN.sub(lambda m, where=where: convert_token(vm, m, where), comment)
            out.append(line)
        else:
            out.append(TOKEN.sub(lambda m, where=where: convert_token(vm, m, where), line))
    return "".join(out)


def convert_functions_csv(vm, path):
    rows = list(csv.reader(open(path)))
    header, body = rows[0], rows[1:]
    new = []
    for addr, name in body:
        v = int(addr, 16)
        n, how = vm.to_v11(v)
        if n is None or not how.startswith("function"):
            log.append("%s: %s %s NOT MAPPED (%s)" % (path, addr, name, how))
            raise SystemExit("cannot map %s %s: %s" % (addr, name, how))
        new.append(("%08x" % n, name))
        if n != v:
            log.append("%s: %s -> %08x %s (%s)" % (path, addr, n, name, how))
    new.sort()
    buf = io.StringIO()
    w = csv.writer(buf, lineterminator="\n")
    w.writerow(header)
    w.writerows(new)
    return buf.getvalue()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    fn10 = vmod.load_functions(REPO / "build/decomp/v10_functions.csv")
    fn11 = vmod.load_functions(REPO / "build/decomp/v11_functions.csv")
    vm = vmod.VersionMap(fn10, fn11)

    changes = {}
    changes["symbols/functions.csv"] = convert_functions_csv(vm, REPO / "symbols/functions.csv")
    for header in sorted((REPO / "include").glob("z3D*.h")):
        rel = str(header.relative_to(REPO))
        changes[rel] = convert_text(vm, header.read_text(), rel, only_comments=True)
    docs = sorted(str(p.relative_to(REPO)) for p in (REPO / "docs").rglob("*.md"))
    for rel in docs + ["README.md", "CONTRIBUTING.md", "src/README.md"]:
        if rel in SKIP_FILES:
            continue
        changes[rel] = convert_text(vm, (REPO / rel).read_text(), rel)

    kept = sum(1 for entry in log if "KEPT" in entry)
    moved = sum(1 for entry in log if "->" in entry)
    (REPO / "build/decomp").mkdir(parents=True, exist_ok=True)
    (REPO / "build/decomp/convert_to_v11.log").write_text("\n".join(log) + "\n")
    print("addresses changed: %d; kept and marked (1.0): %d; see build/decomp/convert_to_v11.log" % (moved, kept))
    if args.dry_run:
        return
    for rel, text in changes.items():
        (REPO / rel).write_text(text)


if __name__ == "__main__":
    main()
