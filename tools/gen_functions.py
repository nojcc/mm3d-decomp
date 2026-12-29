#!/usr/bin/env python3
"""gen_functions.py: write config/us/functions.csv, the build's function table.

Each row is one piece of .text: a function's entry, its size up to the next entry
(so the pieces cover .text exactly, literal pools included), its code size (the
size without the literal pool at its end, which is how armcc sizes a function
symbol and what progress counts), and whether it is Thumb. Names are not here; they come from symbols/functions.csv, and an unnamed
function is FUN_<address>.

Input: build/decomp/v11_functions.csv from tools/ghidra/analyze.sh v11, and the
exheader for .text's bounds. The table holds addresses and sizes only, no game bytes.

Usage:
  python3 tools/gen_functions.py           write the table
  python3 tools/gen_functions.py --check   exit 1 if the committed table differs, 77 without its inputs
"""

import argparse
import collections
import csv
import difflib
import io
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import arm_scan  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


# Named functions the table still holds inside the piece before them. Each was named after the table was last
# generated, and each starts right after a return or a literal pool, so it is a function of its own; a row for it
# (and for the four thunks at 0x571FEC to 0x572004 that 0x571FBC's row uncovers) changes the pieces and the counts.
# Delete an address here to give the function its row, then regenerate the table and the report.
HELD_NAMES = {
    0x145C8C: "FUN_00145c8c, in 0x145BBC",
    0x1F58F0: "FUN_001f58f0, in 0x1F5850",
    0x3DC94C: "func_80BD6B18, in 0x3DC818",
    0x400604: "EnPoComposer_IdleStill, in 0x400594",
    0x4E4590: "EnTorch2_UpdateIdle, in 0x4E3E44",
    0x571FBC: "func_80A5389C, in 0x5712DC",
    0x5A070C: "FUN_005a070c, in 0x5A0700",
    0x5A0814: "FUN_005a0814, in 0x5A07EC",
    0x5C2248: "FUN_005c2248, in 0x5C21A0",
    0x5EC4D4: "FUN_005ec4d4, in 0x5EC4CC",
    0x5EC70C: "Unk63BF7C_Ctor, in 0x5EC704",
}


def named_addresses():
    """The addresses symbols/functions.csv names, less the held ones: each is an entry of the table."""
    with open(os.path.join(REPO, "symbols", "functions.csv")) as f:
        return {int(r["vaddr"], 16) for r in csv.DictReader(f)} - set(HELD_NAMES)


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
    named = named_addresses()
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
    """(branch targets -> whether one is a BL, words anywhere in the image)."""
    calls = {}  # branch target -> True if some BL/BLX reaches it
    for off in range(0, text_hi - text_lo, 4):
        bt = arm_scan.branch_target(arm_scan.word(code, text_lo, text_lo + off), text_lo + off)
        if bt:
            calls[bt[0]] = calls.get(bt[0], False) or bt[1]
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
            if (
                ends_flow(p1)
                or (k - 1) in pool
                or p1 == 0
                or (p1 == NOP and ((p2 & 0xFFFF4000) == 0xE8BD4000 or ends_flow(p2) or (k - 2) in pool))
            ):
                out.append(x)
                rows[x] = False
                split.append(x)
    print("merged functions: %d pieces split" % len(split))
    return sorted(out), split


def merge_called_nops(code, text_lo, entries, rows, calls, ptrs):
    """A lone NOP that is called starts the function after it: merge the two pieces.

    A named function after it keeps its own piece: the NOP is then a function whose one instruction was
    `b <the next function>`, which armlink's --branchnop made a NOP."""
    named = named_addresses()
    drop = set()
    for i, a in enumerate(entries[:-1]):
        nxt = entries[i + 1]
        if (
            not rows[a]
            and nxt == a + 4
            and arm_scan.word(code, text_lo, a) == NOP
            and a in calls
            and nxt not in calls
            and nxt not in ptrs
            and nxt not in named
        ):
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
    cand = {
        a
        for a in entries
        if not rows[a]
        and ((arm_scan.word(code, text_lo, a) >> 25) & 7) == 5
        and (arm_scan.word(code, text_lo, a) >> 28) not in (0xE, 0xF)
    }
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


def leaves(w):
    """An unconditional instruction after which execution does not reach the next word:
    a branch (B, BX), or any write of pc (MOV/ADD/LDR/LDM/POP into pc)."""
    if (w >> 28) != 0xE:
        return False
    if (w >> 24) == 0xEA:  # b
        return True
    if (w & 0x0FFFFFF0) == 0x012FFF10:  # bx rN
        return True
    if (w & 0x0E000000) == 0x08000000 and (w & (1 << 20)) and (w & 0x8000):  # ldm with pc
        return True
    if (w & 0x0C100000) == 0x04100000 and ((w >> 12) & 0xF) == 15:  # ldr pc
        return True
    if (w & 0x0C000000) == 0x00000000 and ((w >> 12) & 0xF) == 15 and ((w >> 21) & 0xF) not in (8, 9, 10, 11):
        return True  # data processing into pc (not TST/TEQ/CMP/CMN)
    return False


def adjusts_this(w):
    """add or sub r0, r0, #imm: a C++ this-adjusting thunk's one instruction."""
    return (w & 0xFFFFF000) in (0xE2800000, 0xE2400000)


def early_return(code, text_lo, p, a):
    """Whether [p, a) is straight code to a bx lr whose only branch is a conditional one to a: what a function does
    before its push when it can return early."""
    ws = [arm_scan.word(code, text_lo, x) for x in range(p, a, 4)]
    if ws[-1] != 0xE12FFF1E or any(leaves(w) for w in ws[:-1] if (w >> 28) == 0xE):
        return False
    targets = [bt for k, w in enumerate(ws) for bt in [arm_scan.branch_target(w, p + 4 * k)] if bt]
    return targets == [(a, False, False)]


def merge_fallthrough(code, text_lo, entries, rows, calls):
    """armcc with --split_sections never runs from one function into the next, so a piece whose
    code does not end in a branch, a return or another write of pc continues into the piece after
    it: Ghidra split a function at its push when the compiler scheduled loads before it, or at a
    64 KB boundary. The next piece is merged into it, unless a BL calls the next piece, the last
    word is not an unconditional instruction (data), a NOP pads the next piece's start (functions
    are aligned; armcc chains a tail into the next function this way, after a pop {.., lr}), or the
    piece is a C++ this-adjusting thunk (add/sub r0, r0, #imm) in front of its target."""
    bl = {t for t, link in calls.items() if link}
    named = named_addresses()
    out, merged = [], 0
    for i, a in enumerate(entries):
        if out and i > 0:
            p = out[-1]
            if (
                not rows[p]
                and not p & 3
                and not rows[a]
                and a not in named
                and a - p == 4
                and (arm_scan.word(code, text_lo, p) & 0xFFFF4000) == 0xE92D4000
            ):
                # a lone push {.., lr} is no function: Ghidra cut the function after its first
                # instruction (a BL that seems to reach the next word is a misread data word)
                merged += 1
                continue
            if (
                not rows[p]
                and not p & 3
                and not rows[a]
                and a not in bl
                and a not in named
                and a - p == 4
                and p in named
                and adjusts_this(arm_scan.word(code, text_lo, p))
            ):
                # a named function whose first instruction is add/sub r0, r0, #imm (it calls another with a member's
                # address, scheduled before its push): nothing else reaches the rest, so it is no thunk
                merged += 1
                continue
            if (
                not rows[p]
                and not p & 3
                and not rows[a]
                and a not in bl
                and a not in named
                and (arm_scan.word(code, text_lo, a - 4) & 0xFFFF4000) == 0xE8BD4000
                and (arm_scan.word(code, text_lo, a) >> 24) == 0xEA
            ):
                # pop {.., lr}, then b: the tail call the pop belongs to, cut off by Ghidra
                merged += 1
                continue
            if (
                not rows[p]
                and not p & 3
                and not rows[a]
                and a not in bl
                and a not in named
                and p in named
                and (arm_scan.word(code, text_lo, a) & 0xFFFF4000) == 0xE92D4000
                and early_return(code, text_lo, p, a)
            ):
                # a named function's early return before its frame: Ghidra started the function at the push
                merged += 1
                continue
            if not rows[p] and not p & 3 and not rows[a] and a not in bl and a not in named:
                csize = arm_scan.code_size(code, text_lo, p, a - p)
                ws = [arm_scan.word(code, text_lo, p + 4 * k) for k in range(csize // 4)]
                padded = arm_scan.word(code, text_lo, a - 4) == NOP  # alignment: a function boundary
                while ws and ws[-1] in (NOP, 0):
                    ws.pop()
                last = ws[-1] if ws else None
                if (
                    last is not None
                    and (last & 0x0FFFFFFF) == 0x012FFF1E
                    and (last >> 28) < 0xE
                    and (arm_scan.word(code, text_lo, a) & 0xFFFF4000) == 0xE92D4000
                ):
                    # a conditional return, then the push: armcc's early return before the frame
                    # (Ghidra started the function at the push). When the piece before holds the end
                    # of another function too (an unconditional return or branch, then its pool),
                    # the early return's function starts after that: split there.
                    pool = arm_scan.pool_words(code, text_lo, p, a - p)
                    j = max((k for k in range(len(ws) - 1) if k not in pool and leaves(ws[k])), default=None)
                    if j is not None:
                        t = j + 1
                        while t < len(ws) and (t in pool or ws[t] in (NOP, 0)):
                            t += 1
                        inner = {
                            bt[0]
                            for k in range(t)
                            if k not in pool
                            for bt in [arm_scan.branch_target(ws[k], p + 4 * k)]
                            if bt and not bt[1]
                        }
                        if t < len(ws) and p + 4 * t not in inner:
                            out.append(p + 4 * t)
                            rows[p + 4 * t] = False
                    merged += 1
                    continue
                # Only an unconditional instruction can be a function's last: a word with another
                # condition is data (a string's tail, a table). pop {.., lr} then NOP is armcc's
                # chained tail into the next function (split_merged), not a fall-through.
                if (
                    last is not None
                    and not padded
                    and (last >> 28) == 0xE
                    and not leaves(last)
                    and (last & 0xFFFF8000) != 0xE8BD0000
                    and not (len(ws) == 1 and adjusts_this(last))
                    and classify(code, text_lo, p, a - p, False, ()) == "func"
                ):
                    merged += 1
                    continue
        out.append(a)
    print("fall-through pieces: %d merged into the piece before" % merged)
    return out


def writes_pc(w):
    """Any instruction (of any condition) that writes pc: a jump table's ldr/add pc."""
    if (w & 0x0C100000) == 0x04100000 and ((w >> 12) & 0xF) == 15:
        return True
    return (w & 0x0C000000) == 0 and ((w >> 12) & 0xF) == 15 and ((w >> 21) & 0xF) not in (8, 9, 10, 11)


def jump_table_at(code, text_lo, text_hi, j):
    """The case addresses in the table after the switch's jump at j."""
    cases = []
    t = j + 8
    while t < text_hi:
        v = arm_scan.word(code, text_lo, t)
        if not (j < v < j + 0x10000 and v % 4 == 0):
            break
        cases.append(v)
        t += 4
    return cases


def jump_tables(code, text_lo, text_hi):
    """armcc's switch: ldr pc, [pc, rN, lsl #2] (any condition), then a branch to the default
    case, then a table of case addresses. Returns (set of table word addresses, set of case
    addresses)."""
    words, cases = set(), set()
    for off in range(0, text_hi - text_lo - 8, 4):
        j = text_lo + off
        w = arm_scan.word(code, text_lo, j)
        if (w & 0x0FFFFFF0) != 0x079FF100:  # ldr pc, [pc, rN, lsl #2]
            continue
        table = jump_table_at(code, text_lo, text_hi, j)
        words.update(j + 8 + 4 * k for k in range(len(table)))
        cases.update(table)
    return words, cases


def merge_jump_tables(entries, table_words, cases, calls):
    """An entry on a jump table's word, or on one of its cases, is the middle of the switch's
    function: merged, unless a BL calls it or it is named."""
    named = named_addresses()

    def keep(a):
        return a in named or calls.get(a)

    out = [a for a in entries if keep(a) or (a not in table_words and a not in cases)]
    print("jump tables: %d entries inside a table or on a case merged" % (len(entries) - len(out)))
    return out


def merge_switch_middles(code, text_lo, text_hi, entries, calls):
    """An entry after a switch's jump and before its last case, when the jump is in the piece just before, is the middle
    of the switch's function: a block that its cases share. Merged, unless a BL calls it or it is named."""
    named = named_addresses()
    ends = []  # (the jump, its last case)
    for off in range(0, text_hi - text_lo - 8, 4):
        j = text_lo + off
        if (arm_scan.word(code, text_lo, j) & 0x0FFFFFF0) != 0x079FF100:  # ldr pc, [pc, rN, lsl #2]
            continue
        cases = jump_table_at(code, text_lo, text_hi, j)
        if cases:
            ends.append((j, max(cases)))
    out = []
    for a in entries:
        if out and a not in named and not calls.get(a) and any(out[-1] <= j < a <= m for j, m in ends):
            continue
        out.append(a)
    print("switches: %d entries between a jump and its last case merged" % (len(entries) - len(out)))
    return out


def computed_jump(w):
    """A write of pc from a register (a switch's dispatch), other than a return through lr or
    a pop: add pc, pc, rN, lsl #k; ldr pc, [rA, rB]; mov pc, rN (rN not lr)."""
    if not writes_pc(w):
        return False
    if (w & 0x0E000000) == 0x04000000:  # ldr pc, [rN, #imm]: a return only when rN is sp
        return ((w >> 16) & 0xF) != 13
    if (w & 0x0E000000) == 0x06000000:  # ldr pc, [rN, rM]
        return True
    return (w & 0x02000000) == 0 and not ((w & 0x0FFFFFFF) == 0x01A0F00E)  # register operand, not mov pc, lr


def after_returned_pool(ws, pool, k):
    """Word k follows a literal pool that follows an unconditional return or tail branch."""
    j = k - 1
    while j >= 0 and j in pool:
        j -= 1
    return j >= 1 and leaves(ws[j]) and not writes_pc(ws[j - 1])


def split_after_return(code, text_lo, text_hi, entries, rows, cases, calls):
    """Split off a function that follows another's return in the same piece.

    Ghidra misses a function that nothing calls directly (one reached through a pointer) when it
    sits right after another function. An instruction after an unconditional return or branch
    that no branch anywhere reaches, that no load reads, and that is not padding or a jump
    table's case starts a new function. So does one right after the literal pool of a function that
    returned (a leaf, `bx lr`, or a lone tail branch out of the piece: an empty function or a
    one-call wrapper, reached through a pointer or a branch from elsewhere). A piece with a computed jump (add pc, pc, rN,
    lsl #k) is left alone: its cases are reached by arithmetic on pc."""
    out, split = [], 0
    for i, a in enumerate(entries):
        out.append(a)
        if rows[a] or a & 3:
            continue
        end = entries[i + 1] if i + 1 < len(entries) else text_hi
        n = (end - a) // 4
        pool = arm_scan.pool_words(code, text_lo, a, end - a)
        ws = [arm_scan.word(code, text_lo, a + 4 * k) for k in range(n)]
        if any(computed_jump(w) for k, w in enumerate(ws) if k not in pool):
            continue  # a switch's cases are reached by computing pc: no telling them from functions
        targets = {w for w in ws if a <= w < end}  # jump tables: ldr pc from a table of addresses
        for k, w in enumerate(ws):
            if k in pool:
                continue
            bt = arm_scan.branch_target(w, a + 4 * k)
            if bt and a <= bt[0] < end:
                targets.add(bt[0])
        for k in range(1, n):
            x, w, prev = a + 4 * k, ws[k], ws[k - 1]
            if (k - 1) in pool and k not in pool and after_returned_pool(ws, pool, k):
                bt = arm_scan.branch_target(w, x)
                tail_out = (w >> 24) == 0xEA and bt and not (a <= bt[0] < end)
                if (
                    w not in (0, NOP)
                    and (w >> 28) == 0xE
                    and ((w >> 24) != 0xEA or tail_out)
                    and x not in targets
                    and x not in cases
                ):
                    out.append(x)
                    rows[x] = False
                    split += 1
                continue
            if (
                leaves(prev)
                and k not in pool
                and (k - 1) not in pool
                and w not in (0, NOP)
                and (w >> 28) == 0xE
                and (w >> 24) != 0xEA
                and x not in targets
                and x not in cases
                and x not in calls
                and (k < 2 or not writes_pc(ws[k - 2]))
            ):
                out.append(x)
                rows[x] = False
                split += 1
    print("functions after a return: %d split off" % split)
    return sorted(out)


def split_trailing_nops(code, text_lo, text_hi, entries, rows):
    """A NOP at the end of an ARM piece, right after an unconditional return or branch or after the
    function's literal pool, is alignment padding: armcc's symbol never holds it, so it becomes a pad
    piece of its own and the function's piece is the size of its symbol. (A NOP right after other code
    is armlink's --branchnop, a `b` to the next function that is part of the function: kept.)"""
    out, split = list(entries), 0
    for i, a in enumerate(entries):
        if rows[a] or a & 3:
            continue
        end = entries[i + 1] if i + 1 < len(entries) else text_hi
        n = (end - a) // 4
        if n < 3 or (end - a) % 4 or arm_scan.word(code, text_lo, end - 4) != NOP:
            continue
        pool = arm_scan.pool_words(code, text_lo, a, end - a)
        if (n - 1) in pool:
            continue
        prev = arm_scan.word(code, text_lo, end - 8)
        if (n - 2) in pool or leaves(prev):
            out.append(end - 4)
            rows[end - 4] = False
            split += 1
    print("trailing NOPs: %d split off as padding" % split)
    return sorted(out)


def thumb_leaf(code, text_lo, x, end):
    """Thumb code at x that is not ARM: its first word has a condition other than "always" (or is a
    Thumb push {.., lr}), and its halfwords run, without a zero or 0xFFFF halfword, to a Thumb return
    (bx lr or pop {.., pc}) before end. Returns the address after that return, else None."""
    w = arm_scan.word(code, text_lo, x)
    if (w >> 28) == 0xE and not arm_scan.thumb_push(w & 0xFFFF):
        return None
    for y in range(x, min(end, x + 64), 2):
        h = arm_scan.half(code, text_lo, y)
        if h in (0, 0xFFFF):
            return None
        if h == 0x4770 or (h & 0xFF00) == 0xBD00:
            return y + 2
    return None


def leaf(ws, pool, k):
    """The code at word k reaches an unconditional bx lr within eight words, with no branch or pool
    word on the way: a short leaf function (an empty one is a lone bx lr)."""
    for j in range(k, min(k + 8, len(ws))):
        if j in pool or ((ws[j] >> 25) & 7) == 5 or (writes_pc(ws[j]) and ws[j] != 0xE12FFF1E):
            return False
        if ws[j] == 0xE12FFF1E:
            return True
    return False


def crosses(code, text_lo, a, x, end, pool):
    """A B (not BL) in [x, end) lands in [a, x), or one in [a, x) lands in [x, end): the code on both
    sides of x is one function."""
    for y in range(a, end, 4):
        if (y - a) // 4 in pool:
            continue
        bt = arm_scan.branch_target(arm_scan.word(code, text_lo, y), y)
        if not bt or bt[1]:
            continue
        if (y >= x and a < bt[0] < x) or (y < x and x <= bt[0] < end):
            return True
    return False


def split_after_pool(code, text_lo, text_hi, entries, rows, cases, calls, ptrs):
    """Split off the code that follows an ARM function's end (its last return or tail branch, then its
    literal pool) inside the same piece, when that code starts a function: a push (stmdb sp!) in its
    first two words, a named address, the target of a BL, or a short leaf whose address a word holds
    (an action function's pointer); or Thumb code (a Thumb push {.., lr}, or a Thumb leaf that is no
    ARM instruction, ending in a Thumb return).

    split_after_return already does this in pieces without a computed jump; this step also covers the
    pieces it leaves alone (a switch elsewhere in the piece), where only an entry with one of those
    signs is split. A big function can hold a pool in its middle, after an unconditional branch, so no
    split is made where a branch joins the code on both sides. A Thumb leaf is split after each Thumb
    return whose next halfword starts more code, so two leaves in a row are two pieces. A Thumb routine
    with a frame is one piece up to the next entry: its address is returned in `whole`, which the
    Thumb library step leaves as it is (the table's row at 0x303AC8 was cut so by hand, and it is
    kept: the three routines in it that 0x103304 calls are not split)."""
    named = named_addresses()
    bl = {t for t, link in calls.items() if link}
    out, arm, thumb, whole = [], 0, 0, set()
    for i, a in enumerate(entries):
        out.append(a)
        if rows[a] or a & 3:
            continue
        end = entries[i + 1] if i + 1 < len(entries) else text_hi
        n = (end - a) // 4
        pool = arm_scan.pool_words(code, text_lo, a, end - a)
        ws = [arm_scan.word(code, text_lo, a + 4 * k) for k in range(n)]
        for k in range(2, n):
            x, w = a + 4 * k, ws[k]
            if not ((k - 1) in pool and k not in pool and after_returned_pool(ws, pool, k)):
                continue
            if x in cases or w in (0, NOP):
                continue
            pushes = any((ws[j] & 0xFFFF0000) == 0xE92D0000 for j in (k, k + 1) if j < n and j not in pool)
            if (w >> 28) == 0xE and (pushes or x in named or x in bl or (x in ptrs and leaf(ws, pool, k))):
                if crosses(code, text_lo, a, x, end, pool):
                    continue  # a branch joins the code before and after: one function with its pool inside
                if x not in out:
                    out.append(x)
                    rows[x] = False
                    arm += 1
                continue
            y = thumb_leaf(code, text_lo, x, end)
            if y is None:
                continue
            out.append(x)
            rows[x] = True
            thumb += 1
            if arm_scan.thumb_push(arm_scan.half(code, text_lo, x)):
                whole.add(x)  # a Thumb routine with a frame: left whole, its end is not its first pop
                break
            while y < end and thumb_leaf(code, text_lo, y, end):
                out.append(y)
                rows[y] = True
                thumb += 1
                y = thumb_leaf(code, text_lo, y, end)
            break
    print("functions after a literal pool: %d ARM and %d Thumb split off" % (arm, thumb))
    return sorted(set(out)), whole


def thumb_behind_arm(code, text_lo, bounds, rows):
    """The first Thumb routine behind the literal pool of each ARM piece that holds one: a push {.., lr}
    right after a pool word, which a BL in a Thumb piece calls."""
    called = set()
    for a, end in bounds:
        if rows[a]:
            called |= arm_scan.thumb_calls(code, text_lo, a, end - a)
    out = set()
    for a, end in bounds:
        if rows[a] or a & 3:
            continue
        inside = sorted(
            t for t in called if a < t < end and t % 4 == 0 and arm_scan.thumb_push(arm_scan.half(code, text_lo, t))
        )
        if not inside:
            continue
        pool = arm_scan.pool_words(code, text_lo, a, end - a)
        out |= set([t for t in inside if (t - a) // 4 - 1 in pool and (t - a) // 4 not in pool][:1])
    return out


def thumb_entries(code, text_lo, text_hi, entries, rows, ptrs, whole=frozenset()):
    """Entries of the Thumb runtime library (docs/runtime_library.md).

    Ghidra found the library's Thumb routines only where something reached them directly, so a
    routine reached through a veneer, by a call from a neighbour or by a pointer ended up inside
    the piece before it. A new Thumb entry goes on:

    - the target of an ARM-to-Thumb veneer (add ip, pc, #n; bx ip); a veneer that nothing runs
      into starts an ARM piece of its own, and Thumb code between a veneer and its target (after
      a push) a Thumb piece; a long veneer (ldr pc, [pc, #-4]; .word target+1) is an ARM piece
      of its own too;
    - the target of a Thumb BL/BLX, an ARM BLX, or an adr-plus-one (a callback), when it starts
      like a function: a push, or after a return, a branch, padding or a literal pool;
    - an address with the Thumb bit held in a word anywhere in the image, when it starts after a
      return or a branch, or with a push (a pointer alone is too common to trust otherwise);
    - a push {.., lr} right after a return or a branch (not in a literal pool), as split_merged
      does for ARM;
    - in an ARM piece, a push {.., lr} right after the literal pool that a Thumb BL calls: the
      Thumb code from there on is a piece, which the rules above then split (EnBb_SetupFlyIdle's).

    A Thumb entry nothing reaches, right after an instruction that does not end the flow, is the
    middle of the routine before it: merged back.
    """
    word = lambda a: arm_scan.word(code, text_lo, a)  # noqa: E731
    half = lambda a: arm_scan.half(code, text_lo, a)  # noqa: E731

    def bounds():
        return list(zip(entries, entries[1:] + [text_hi]))

    def after_pool(x):
        return x % 4 == 0 and 0x100000 <= word(x - 4) < 0x800000

    def starts_like(x):
        p = half(x - 2)
        return arm_scan.thumb_push(half(x)) or arm_scan.thumb_ends_flow(p) or p in (0, 0x46C0) or after_pool(x)

    def data_like(x):
        return half(x) in (0, 0xFFFF)

    behind = thumb_behind_arm(code, text_lo, bounds(), rows)
    for x in behind:
        rows[x] = True
    entries = sorted(set(entries) | behind)
    add_thumb, add_arm = set(), set()
    calls = set()
    for a, end in bounds():
        if rows[a]:
            calls |= arm_scan.thumb_calls(code, text_lo, a, end - a)
            calls |= arm_scan.thumb_adr_targets(code, text_lo, a, end - a)
        else:
            for off in range(0, end - a - 3, 4):
                bt = arm_scan.branch_target(word(a + off), a + off)
                if bt and bt[2]:  # BLX to Thumb
                    calls.add(bt[0])
        for x in range((a + 3) & ~3, end - 7, 4):
            if word(x) == 0xE51FF004 and word(x + 4) & 1 and not rows[a]:  # ldr pc, [pc, #-4]; .word t|1
                add_arm.add(x)  # a long veneer: the linker's, one per Thumb target
                if text_lo <= word(x + 4) < text_hi:
                    add_thumb.add(word(x + 4) & ~1)
                continue
            t = arm_scan.veneer_target(word(x), word(x + 4), x)
            if t is None:
                continue
            add_thumb.add(t)
            # the veneer is an ARM piece of its own unless code runs into it
            runs_in = not arm_scan.thumb_ends_flow(half(x - 2)) if rows[a] else not leaves(word(x - 4))
            if x != a and (not runs_in or rows[a]):
                add_arm.add(x)
            if t > x + 8 and arm_scan.thumb_push(half(x + 8)):
                add_thumb.add(x + 8)
    for a, end in bounds():
        if not rows[a] or a in whole:
            continue
        # a push {.., lr} after a return or branch starts a routine, as split_merged does for ARM;
        # a literal-pool slot that happens to look like one does not
        slots = set()
        for x in range(a, end - 1, 2):
            h = half(x)
            if (h & 0xF800) == 0x4800:
                slots.add(((x + 4) & ~3) + (h & 0xFF) * 4)
        for x in range(a + 2, end - 1, 2):
            if (half(x) & 0xFF00) == 0xB500 and arm_scan.thumb_ends_flow(half(x - 2)) and (x & ~3) not in slots:
                if ((x - 2) & ~3) not in slots:
                    add_thumb.add(x)
        for t in calls:
            if a < t < end and starts_like(t) and not data_like(t):
                add_thumb.add(t)
        for t in range(a + 2, end, 2):
            if (t | 1) in ptrs and not data_like(t):
                p = half(t - 2)
                if arm_scan.thumb_push(half(t)) or arm_scan.thumb_ends_flow(p):
                    add_thumb.add(t)
    added = 0
    for t in sorted(add_thumb | add_arm):
        if t not in rows or (t in add_thumb and not rows[t]):
            if t not in rows:
                added += 1
            rows[t] = t in add_thumb
    entries = sorted(set(entries) | add_thumb | add_arm)
    reached = calls | add_thumb | {p & ~1 for p in ptrs if p & 1}
    out, merged = [], 0
    for a in entries:
        if rows[a] and out and a not in reached and not starts_like(a):
            merged += 1
            continue
        out.append(a)
    print("Thumb library: %d entries added, %d mid-routine entries merged" % (added + len(behind), merged))
    return out


def classify(code, text_lo, a, size, thumb, calls, ptrs=()):
    """func, pad (NOP or zero words nobody branches or points to) or data (never code).

    A lone NOP a pointer reaches (a vtable slot, an actor's table) is a function: its one instruction was
    `b <the next function>`, which armlink's --branchnop made a NOP."""
    if thumb or a & 3 or a in calls:
        return "func"
    if size == 4 and a in ptrs and arm_scan.word(code, text_lo, a) == NOP:
        return "func"
    ws = [arm_scan.word(code, text_lo, a + 4 * k) for k in range(size // 4)]
    if all(w in (NOP, 0) for w in ws):
        return "pad"
    if (ws[0] >> 28) == 0:  # an EQ-conditional first instruction: no function starts so
        return "data"
    return "func"


def render(code, text_lo, text_hi, entries, rows, calls, ptrs):
    """The table's CSV text, and how many pieces of each kind it has."""
    buf = io.StringIO()
    w = csv.writer(buf, lineterminator="\n")
    w.writerow(["address", "size", "code", "thumb", "kind"])
    kinds = collections.Counter()
    ends = dict(zip(entries, entries[1:] + [text_hi]))
    kind_of = {a: classify(code, text_lo, a, ends[a] - a, rows[a], calls, ptrs) for a in entries}
    for a in entries:
        end = ends[a]
        size = end - a
        csize = size if rows[a] or a & 3 else arm_scan.code_size(code, text_lo, a, size)
        if (
            not rows[a]
            and not a & 3
            and csize == size - 4
            and arm_scan.word(code, text_lo, end - 4) == NOP
            and kind_of.get(end) == "func"
            and not rows[end]
        ):
            # armlink's --branchnop: the NOP was `b <the next function>`, part of armcc's symbol
            csize = size
        kinds[kind_of[a]] += 1
        w.writerow(["%08x" % a, size, csize, int(rows[a]), kind_of[a]])
    return buf.getvalue(), kinds


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true", help="exit 1 if the committed table differs; write nothing")
    args = ap.parse_args()
    ghidra = os.path.join(REPO, "build", "decomp", "v11_functions.csv")
    if args.check and not (os.path.exists(ghidra) and os.path.exists(os.path.join(REPO, "orig", "us", "code.bin"))):
        print("gen_functions: no Ghidra function list or code.bin")
        return 77
    with open(os.path.join(REPO, "orig", "us", "exheader.bin"), "rb") as f:
        ex = f.read(0x40)
    text_lo, text_pages, _ = struct.unpack_from("<III", ex, 0x10)
    text_hi = text_lo + text_pages * 0x1000
    rows = {}
    with open(ghidra) as f:
        for r in csv.DictReader(f):
            a = int(r["entry"], 16)
            if text_lo <= a < text_hi:
                rows[a] = r["thumb"] == "1"
    # names must sit on an entry: add any named address Ghidra did not list
    added = [a for a in sorted(named_addresses()) if a not in rows]
    for a in added:
        rows[a] = bool(a & 3)  # an ARM function starts on a word, so one that does not is Thumb
    print("named entries: %d added, %d held" % (len(added), len(HELD_NAMES)))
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
    print(
        "  of them in the %d pieces of 4 KB or more: %d"
        % (len(big), sum(1 for x in split if any(a < x < b for a, b in big)))
    )
    calls, ptrs = references(code, text_lo, text_hi)
    entries = merge_called_nops(code, text_lo, entries, rows, calls, ptrs)
    entries = fix_misread_entries(code, text_lo, entries, rows, calls, ptrs)
    table_words, cases = jump_tables(code, text_lo, text_hi)
    entries = merge_jump_tables(entries, table_words, cases, calls)
    entries = merge_switch_middles(code, text_lo, text_hi, entries, calls)
    entries = merge_fallthrough(code, text_lo, entries, rows, calls)
    entries = split_after_return(code, text_lo, text_hi, entries, rows, cases, calls)
    entries, whole = split_after_pool(code, text_lo, text_hi, entries, rows, cases, calls, ptrs)
    entries = thumb_entries(code, text_lo, text_hi, entries, rows, ptrs, whole)
    entries = split_trailing_nops(code, text_lo, text_hi, entries, rows)
    table, kinds = render(code, text_lo, text_hi, entries, rows, calls, ptrs)
    print("kinds: %s" % ", ".join("%s %d" % kv for kv in sorted(kinds.items())))
    out = os.path.join(REPO, "config", "us", "functions.csv")
    if args.check:
        with open(out, newline="") as f:
            old, new = f.read().splitlines(), table.splitlines()
        diff = [d for d in difflib.unified_diff(old, new, "committed", "generated", n=0, lineterm="")]
        if diff:
            print("gen_functions: the generated table differs from config/us/functions.csv:")
            print("\n".join(diff[:40]))
            return 1
        print("gen_functions: config/us/functions.csv is what the generator writes, %d pieces" % len(entries))
        return 0
    with open(out, "w", newline="") as f:
        f.write(table)
    print("wrote %s: %d functions covering 0x%x-0x%x" % (out, len(entries), text_lo, text_hi))
    return 0


if __name__ == "__main__":
    sys.exit(main())
