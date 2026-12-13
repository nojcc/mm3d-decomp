#!/usr/bin/env python3
"""Count how many words a compiled function is off from the game's (the near-miss measure).

    python3 tools/words_off.py OBJ SYMBOL [ADDR [SIZE]]

ADDR defaults to SYMBOL's row in symbols/functions.csv and SIZE to the code size in config/us/functions.csv.

The method of God Hand's .review/variant.sh, for ARM: both sides become lists of 32-bit words, aligned with
difflib.SequenceMatcher; each block that is not equal counts its longer side. Relocated words are reduced to
their opcode on both sides, at the compiled side's relocation offsets: a call or jump to "bl"/"b" (with its
condition), a data word to "word". A branch whose target leaves the function is reduced the same way on the
game's side, so a call matches whatever its relocation names. Other words compare whole, opcode and operands:
ARM branches are PC-relative, so a local branch compares equal when its target does.
"""

import csv
import difflib
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CODE_BASE = 0x100000


def elf_function(path, name):
    """(bytes, {offset: reloc type}) of SYMBOL in an ELF32 little-endian relocatable object."""
    d = Path(path).read_bytes()
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    shentsize, shnum, _ = struct.unpack_from("<HHH", d, 0x2E)
    secs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]

    def strtab_of(i):
        return secs[i][4]

    def cstr(off):
        return d[off : d.index(b"\0", off)].decode()

    symtab = next(i for i, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab]
    syms = []
    for k in range(st[5] // 16):
        nm, val, size, info, other, shndx = struct.unpack_from("<IIIBBH", d, st[4] + k * 16)
        syms.append((cstr(strtab_of(st[6]) + nm), val, size, info, shndx))
    pat = re.compile(r"(^|[0-9])%s($|P|[A-Z]?v|E)" % re.escape(name))
    cand = [s for s in syms if s[0] == name] or [s for s in syms if pat.search(s[0]) and (s[3] & 0xF) == 2]
    if not cand:
        sys.exit("%s: no symbol %s" % (path, name))
    if len(cand) > 1 and cand[0][0] != name:
        sys.exit("%s: %s is ambiguous: %s" % (path, name, ", ".join(sorted(s[0] for s in cand))))
    _, val, size, _, shndx = cand[0]
    sec = secs[shndx]
    code = d[sec[4] + val : sec[4] + val + size]
    rel = {}
    for s in secs:
        if s[1] == 9 and s[7] == shndx:  # SHT_REL for this section
            for k in range(s[5] // 8):
                off, info = struct.unpack_from("<II", d, s[4] + k * 8)
                if val <= off < val + size:
                    rel[off - val] = info & 0xFF
    return code, rel


COND = ["eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le", "", ""]


def branch_token(w):
    if (w & 0xFE000000) == 0xFA000000:
        return "blx"
    if (w & 0x0E000000) == 0x0A000000 and (w >> 28) != 0xF:
        return ("bl" if w & 0x01000000 else "b") + COND[w >> 28]
    return None


def branch_target(w, off):
    imm = w & 0xFFFFFF
    if imm & 0x800000:
        imm -= 0x1000000
    t = off + 8 + imm * 4
    if (w & 0xFE000000) == 0xFA000000:
        t += 2 if w & 0x01000000 else 0
    return t


def tokens(code, rel, rel_kind):
    out = []
    n = len(code) // 4
    for i in range(n):
        off = i * 4
        w = struct.unpack_from("<I", code, off)[0]
        bt = branch_token(w)
        if off in rel_kind:
            out.append(rel_kind[off] if rel_kind[off] == "word" else (bt or "reloc"))
        elif bt and not 0 <= branch_target(w, off) < len(code):
            out.append(bt)
        else:
            out.append("%08x" % w)
    return out


def words_off(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != "equal")


def lookup(name):
    for r in csv.reader(open(ROOT / "symbols/functions.csv")):
        if r[1] == name:
            return int(r[0], 16)
    sys.exit("no address for %s; pass ADDR" % name)


def code_size(addr):
    for r in csv.reader(open(ROOT / "config/us/functions.csv")):
        if r[0] != "address" and int(r[0], 16) == addr:
            return int(r[2])
    sys.exit("no function at 0x%x in config/us/functions.csv; pass SIZE" % addr)


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    obj, name = sys.argv[1], sys.argv[2]
    addr = int(sys.argv[3], 16) if len(sys.argv) > 3 else lookup(name)
    size = int(sys.argv[4], 0) if len(sys.argv) > 4 else code_size(addr)
    code, rel = elf_function(obj, name)
    # R_ARM_ABS32 (2) is a data word; calls and jumps (R_ARM_PC24 1, CALL 28, JUMP24 29) keep their opcode.
    kinds = {off: ("word" if t == 2 else "branch") for off, t in rel.items()}
    game = (ROOT / "orig/us/code.bin").read_bytes()[addr - CODE_BASE : addr - CODE_BASE + size]
    a = tokens(game, rel, kinds)
    b = tokens(code, rel, kinds)
    while len(b) > len(a) and b[-1] == "%08x" % 0xE320F000:  # alignment padding after the function
        b.pop()
    print("%s: %d words, %d off (game %d)" % (name, len(b), words_off(a, b), len(a)))


if __name__ == "__main__":
    main()
