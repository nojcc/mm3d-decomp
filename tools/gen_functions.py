#!/usr/bin/env python3
"""gen_functions.py: write config/us/functions.csv, the build's function table.

Each row is one piece of .text: a function's entry, its size up to the next entry
(so the pieces cover .text exactly, literal pools included), and whether it is
Thumb. Names are not here; they come from symbols/functions.csv, and an unnamed
function is FUN_<address>.

Input: build/decomp/v11_functions.csv from tools/ghidra/analyze.sh v11, and the
exheader for .text's bounds. The table holds addresses and sizes only, no game bytes.

Usage: python3 tools/gen_functions.py
"""
import csv
import os
import struct

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    with open(os.path.join(REPO, "orig", "us", "exheader.bin"), "rb") as f:
        ex = f.read(0x40)
    text_lo, text_pages, _ = struct.unpack_from("<III", ex, 0x10)
    text_hi = text_lo + text_pages * 0x1000
    rows = {}
    with open(os.path.join(REPO, "build", "decomp", "v11_functions.csv")) as f:
        for r in csv.DictReader(f):
            a = int(r["entry"], 16)
            if text_lo <= a < text_hi:
                rows[a] = r["thumb"] == "1"
    # names must sit on an entry: add any named address Ghidra did not list
    with open(os.path.join(REPO, "symbols", "functions.csv")) as f:
        for r in csv.DictReader(f):
            a = int(r["vaddr"], 16)
            if a not in rows:
                rows[a] = False
                print("added named entry %08x %s" % (a, r["name"]))
    entries = sorted(rows)
    if entries[0] != text_lo:
        entries.insert(0, text_lo)
        rows[text_lo] = False
    out = os.path.join(REPO, "config", "us", "functions.csv")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["address", "size", "thumb"])
        for i, a in enumerate(entries):
            end = entries[i + 1] if i + 1 < len(entries) else text_hi
            w.writerow(["%08x" % a, end - a, int(rows[a])])
    print("wrote %s: %d functions covering 0x%x-0x%x" % (out, len(entries), text_lo, text_hi))


if __name__ == "__main__":
    main()
