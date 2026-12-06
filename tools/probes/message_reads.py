#!/usr/bin/env python3
"""message_reads.py: how wide does the game read and write the message window's text id and choice index?

    python3 tools/probes/message_reads.py

include/z3Dmessage.h has MessageWindow.textId (+0x3F4) and choiceIndex (+0x430) as s32, read through
Message_GetCurrentTextId (u16) and Message_GetChoiceIndex (u8). This counts, in your orig/us/code.bin:

  - stores: every STR, STRH and STRB at +0x3F4 or +0x430 in MessageWindow_SetText (0x1D0FC4), and their width
  - reads: after each call of MessageMgr_Get (0x1C4FC8), the load of its window (+0x2C) and then of +0x3F4 or
    +0x430 from that window within nine instructions, by width; for a word load of +0x3F4, whether one of the
    next three instructions narrows it to 16 bits (UXTH, or LSL #16)

Nothing from the image is printed but counts and function addresses.
"""

import bisect
import collections
import csv
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BASE = 0x100000
MESSAGE_MGR_GET = 0x1C4FC8
SET_TEXT = 0x1D0FC4
TEXT_ID, CHOICE_INDEX, WINDOW = 0x3F4, 0x430, 0x2C


def load(w):
    """(kind, rn, rt, offset) of an immediate-offset load without writeback, else None."""
    if w >> 28 == 0xF or not (w >> 24) & 1 or (w >> 21) & 1 or not (w >> 20) & 1:
        return None
    sign = 1 if (w >> 23) & 1 else -1
    if (w >> 25) & 7 == 2:
        return ("ldrb" if (w >> 22) & 1 else "ldr", (w >> 16) & 15, (w >> 12) & 15, sign * (w & 0xFFF))
    if (w >> 25) & 7 == 0 and (w >> 22) & 1 and (w & 0x90) == 0x90 and (w >> 5) & 3:
        kind = {1: "ldrh", 2: "ldrsb", 3: "ldrsh"}[(w >> 5) & 3]
        return (kind, (w >> 16) & 15, (w >> 12) & 15, sign * (((w >> 4) & 0xF0) | (w & 0xF)))
    return None


def store(w):
    """(kind, offset) of an immediate-offset store, added offset, without writeback, else None."""
    if w >> 28 == 0xF or not (w >> 24) & 1 or not (w >> 23) & 1 or (w >> 21) & 1 or (w >> 20) & 1:
        return None
    if (w >> 25) & 7 == 2:
        return ("strb" if (w >> 22) & 1 else "str", w & 0xFFF)
    if (w >> 25) & 7 == 0 and (w >> 22) & 1 and (w & 0xF0) == 0xB0:
        return ("strh", ((w >> 4) & 0xF0) | (w & 0xF))
    return None


def narrows16(w, rt):
    uxth = (w & 0x0FFF03F0) == 0x06FF0070 and (w & 15) == rt
    lsl16 = (w & 0x0FE00FFF) == (0x01A00000 | (16 << 7) | rt)
    return uxth or lsl16


def main():
    path = os.path.join(ROOT, "orig", "us", "code.bin")
    if not os.path.exists(path):
        print("message_reads: no orig/us/code.bin")
        return 77
    img = open(path, "rb").read()
    ws = struct.unpack_from("<%dI" % (len(img) // 4), img)
    with open(os.path.join(ROOT, "config", "us", "functions.csv")) as f:
        rows = list(csv.DictReader(f))
    starts = sorted(int(r["address"], 16) for r in rows)
    size = {int(r["address"], 16): int(r["size"]) for r in rows}

    def func(a):
        return starts[bisect.bisect_right(starts, a) - 1]

    stores = collections.Counter()
    first = (SET_TEXT - BASE) // 4
    for w in ws[first : first + size[SET_TEXT] // 4]:
        s = store(w)
        if s and s[1] in (TEXT_ID, CHOICE_INDEX):
            stores[s] += 1
    reads, funcs = collections.Counter(), collections.defaultdict(set)
    for i, w in enumerate(ws):
        if (w >> 24) & 0xF != 0xB or w >> 28 == 0xF:
            continue
        off = w & 0xFFFFFF
        off -= (1 << 24) if off & 0x800000 else 0
        if BASE + 4 * i + 8 + 4 * off != MESSAGE_MGR_GET:
            continue
        window = None
        for j in range(i + 1, i + 10):
            ld = load(ws[j])
            if not ld:
                continue
            kind, rn, rt, o = ld
            if o == WINDOW and rn == 0 and kind == "ldr" and window is None:
                window = rt
            elif window is not None and rn == window and o in (TEXT_ID, CHOICE_INDEX):
                if o == TEXT_ID and kind == "ldr":
                    kind += " narrowed to 16 bits" if any(narrows16(x, rt) for x in ws[j + 1 : j + 4]) else " kept"
                reads[(o, kind)] += 1
                funcs[(o, kind)].add(func(BASE + 4 * i))
    print("MessageWindow_SetText (0x%X) stores:" % SET_TEXT)
    for (kind, o), n in sorted(stores.items(), key=lambda t: t[0][1]):
        print("  +0x%X  %-4s  %d" % (o, kind, n))
    print("reads of MessageMgr_Get()->window after the call:")
    for (o, kind), n in sorted(reads.items()):
        print("  +0x%X  %-28s %3d sites in %3d functions" % (o, kind, n, len(funcs[(o, kind)])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
