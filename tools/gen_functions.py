#!/usr/bin/env python3
"""gen_functions.py: write config/us/functions.csv, the build's function table.

Each row is one piece of .text: a function's entry, its size up to the next entry
(so the pieces cover .text exactly, literal pools included), its code size (the
size without the literal pool at its end, which is how armcc sizes a function
symbol and what progress counts), and whether it is Thumb. Names are not here; they come from symbols/functions.csv, and an unnamed
function is FUN_<address>.

Input: build/decomp/v11_functions.csv from tools/ghidra/analyze.sh v11, and the
exheader for .text's bounds. The table holds addresses and sizes only, no game bytes.

Usage: python3 tools/gen_functions.py
"""
import collections
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import arm_scan  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def drop_pool_entries(code, text_lo, text_hi, entries, rows):
    """Move entries that land in another function's literal pool.

    Ghidra sometimes starts a function on a pool word (a float or a pointer another
    function loads PC-relatively). Such an entry moves to the first word after the
    pool run; if the piece is all pool, it is merged into the piece before it.
    """
    pool = set()
    for i, a in enumerate(entries):
        if rows[a] or a & 3:
            continue
        end = entries[i + 1] if i + 1 < len(entries) else text_hi
        for off in range(0, end - a - (end - a) % 4, 4):
            for t in arm_scan.literal_targets(arm_scan.word(code, text_lo, a + off), a + off):
                if t != a:
                    pool.add(t)
    named = set()
    with open(os.path.join(REPO, "symbols", "functions.csv")) as f:
        named = {int(r["vaddr"], 16) for r in csv.DictReader(f)}
    out = []
    moved = merged = 0
    for i, a in enumerate(entries):
        if a not in pool or a in named or a == text_lo:
            out.append(a)
            continue
        end = entries[i + 1] if i + 1 < len(entries) else text_hi
        n = a
        while n < end and n in pool:
            n += 4
        if n < end:
            out.append(n)
            rows[n] = rows.pop(a)
            moved += 1
        else:
            merged += 1
    if moved or merged:
        print("pool entries: %d moved past their pool, %d merged into the piece before" % (moved, merged))
    return out


NOP = 0xE1A00000  # mov r0, r0


def references(code, text_lo, text_hi):
    """(branch targets, words anywhere in the image) as sets of addresses."""
    calls = set()
    for off in range(0, text_hi - text_lo, 4):
        bt = arm_scan.branch_target(arm_scan.word(code, text_lo, text_lo + off), text_lo + off)
        if bt:
            calls.add(bt[0])
    ptrs = set(struct.unpack_from("<%dI" % (len(code) // 4), code))
    return calls, ptrs


def ends_flow(w):
    """An unconditional return or tail branch: bx lr, pop {.., pc}, ldr pc, [sp], #4, b."""
    return w == 0xE12FFF1E or (w & 0xFFFF8000) == 0xE8BD8000 or w == 0xE49DF004 or (w >> 24) == 0xEA


def split_merged(code, text_lo, text_hi, entries, rows):
    """Split pieces that hold two functions.

    A push {.., lr} right after an unconditional return or tail branch, after the
    function's literal pool or padding, or after a pop {.., lr} that falls through
    (armcc's tail call into the very next function) starts a new function.
    """
    out, split = [], []
    for i, a in enumerate(entries):
        out.append(a)
        if rows[a] or a & 3:
            continue
        end = entries[i + 1] if i + 1 < len(entries) else text_hi
        pool = arm_scan.pool_words(code, text_lo, a, end - a)
        for k in range(2, (end - a) // 4):
            x = a + 4 * k
            if (arm_scan.word(code, text_lo, x) & 0xFFFF4000) != 0xE92D4000:
                continue
            p1 = arm_scan.word(code, text_lo, x - 4)
            p2 = arm_scan.word(code, text_lo, x - 8)
            if (ends_flow(p1) or (k - 1) in pool or p1 == 0
                    or (p1 == NOP and ((p2 & 0xFFFF4000) == 0xE8BD4000 or ends_flow(p2) or (k - 2) in pool))):
                out.append(x)
                rows[x] = False
                split.append(x)
    print("merged functions: %d pieces split" % len(split))
    return sorted(out), split


def merge_called_nops(code, text_lo, entries, rows, calls, ptrs):
    """A lone NOP that is called starts the function after it: merge the two pieces."""
    drop = set()
    for i, a in enumerate(entries[:-1]):
        nxt = entries[i + 1]
        if (not rows[a] and nxt == a + 4 and arm_scan.word(code, text_lo, a) == NOP and a in calls
                and nxt not in calls and nxt not in ptrs):
            drop.add(nxt)
    print("called NOPs: %d merged with the function after them" % len(drop))
    return [a for a in entries if a not in drop]


def fix_misread_entries(code, text_lo, entries, rows, calls, ptrs):
    """Entries that are not function starts at all.

    - A piece that starts on a conditional branch, reached by no call, is the middle of
      the function before it (Ghidra split it there): merged back.
    - A piece whose first halfword is a Thumb push {.., lr} is Thumb code read as ARM.
    """
    # A function cannot start with a conditional branch: the flags are undefined on
    # entry (AAPCS). Words elsewhere that happen to equal the address do not change that.
    cand = {a for a in entries if not rows[a]
            and ((arm_scan.word(code, text_lo, a) >> 25) & 7) == 5
            and (arm_scan.word(code, text_lo, a) >> 28) not in (0xE, 0xF)}
    sources = collections.defaultdict(list)  # candidate -> [(branch address, link)]
    text_hi = entries[-1] + 4
    for off in range(0, text_hi - text_lo, 4):
        bt = arm_scan.branch_target(arm_scan.word(code, text_lo, text_lo + off), text_lo + off)
        if bt and bt[0] in cand:
            sources[bt[0]].append((text_lo + off, bt[1]))
    out, merged, thumbed = [], 0, 0
    for a in entries:
        w = arm_scan.word(code, text_lo, a)
        if a in cand and out and all(not link and out[-1] <= src < a for src, link in sources[a]):
            merged += 1
            continue
        if not rows[a] and a not in calls and (w & 0xFF00) == 0xB500:
            rows[a] = True
            thumbed += 1
        out.append(a)
    print("misread entries: %d mid-function splits merged, %d Thumb functions marked" % (merged, thumbed))
    return out


def classify(code, text_lo, a, size, thumb, calls):
    """func, pad (NOP or zero words nobody branches to) or data (never code)."""
    if thumb or a & 3 or a in calls:
        return "func"
    ws = [arm_scan.word(code, text_lo, a + 4 * k) for k in range(size // 4)]
    if all(w in (NOP, 0) for w in ws):
        return "pad"
    if (ws[0] >> 28) == 0:  # an EQ-conditional first instruction: no function starts so
        return "data"
    return "func"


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
    with open(os.path.join(REPO, "orig", "us", "code.bin"), "rb") as f:
        code = f.read()
    entries = drop_pool_entries(code, text_lo, text_hi, entries, rows)
    bounds = entries + [text_hi]
    big = [(a, b) for a, b in zip(bounds, bounds[1:]) if b - a >= 4096]
    entries, split = split_merged(code, text_lo, text_hi, entries, rows)
    print("  of them in the %d pieces of 4 KB or more: %d"
          % (len(big), sum(1 for x in split if any(a < x < b for a, b in big))))
    calls, ptrs = references(code, text_lo, text_hi)
    entries = merge_called_nops(code, text_lo, entries, rows, calls, ptrs)
    entries = fix_misread_entries(code, text_lo, entries, rows, calls, ptrs)
    out = os.path.join(REPO, "config", "us", "functions.csv")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["address", "size", "code", "thumb", "kind"])
        kinds = collections.Counter()
        for i, a in enumerate(entries):
            end = entries[i + 1] if i + 1 < len(entries) else text_hi
            size = end - a
            csize = size if rows[a] or a & 3 else arm_scan.code_size(code, text_lo, a, size)
            kind = classify(code, text_lo, a, size, rows[a], calls)
            kinds[kind] += 1
            w.writerow(["%08x" % a, size, csize, int(rows[a]), kind])
    print("kinds: %s" % ", ".join("%s %d" % kv for kv in sorted(kinds.items())))
    print("wrote %s: %d functions covering 0x%x-0x%x" % (out, len(entries), text_lo, text_hi))


if __name__ == "__main__":
    main()
