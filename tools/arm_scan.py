"""arm_scan.py: what an ARM function's words are, from the bytes alone.

Shared by gen_functions.py (code size without the trailing literal pool) and the
objdiff target generator (which words are calls, pool data or pointers).
"""

import struct


def word(code, base, addr):
    return struct.unpack_from("<I", code, addr - base)[0]


def literal_targets(w, addr):
    """Addresses a PC-relative load at addr reads (LDR/LDRB/VLDR literal), else ()."""
    if ((w >> 28) & 0xF) == 0xF:
        return ()
    pc = addr + 8
    if (w & 0x0F3F0000) in (0x051F0000, 0x055F0000):  # LDR/LDRB Rt, [pc, #+-imm12]
        imm = w & 0xFFF
        return (pc + imm if w & (1 << 23) else pc - imm,)
    if (w & 0x0F3F0E00) == 0x0D1F0A00:  # VLDR Sd/Dd, [pc, #+-imm8*4]
        imm = (w & 0xFF) * 4
        t = pc + imm if w & (1 << 23) else pc - imm
        return (t, t + 4) if w & 0x100 else (t,)
    if (w & 0x0E5F00F0) in (0x004F00D0,):  # LDRD Rt, [pc, #+-imm8]
        imm = ((w >> 4) & 0xF0) | (w & 0xF)
        t = pc + imm if w & (1 << 23) else pc - imm
        return (t, t + 4)
    if (w & 0x0E5F0090) == 0x005F0090 and (w & 0x60):  # LDRH/LDRSB/LDRSH literal
        imm = ((w >> 4) & 0xF0) | (w & 0xF)
        return ((pc + imm if w & (1 << 23) else pc - imm) & ~3,)
    return ()


def branch_target(w, addr):
    """(target, link, blx) for B/BL/BLX immediate, else None."""
    if ((w >> 25) & 7) != 5:
        return None
    imm = w & 0xFFFFFF
    if imm & 0x800000:
        imm -= 0x1000000
    if ((w >> 28) & 0xF) == 0xF:  # BLX imm: switches to Thumb, H bit is bit 24
        return addr + 8 + imm * 4 + ((w >> 23) & 2), True, True
    return addr + 8 + imm * 4, bool(w & (1 << 24)), False


def pool_words(code, base, start, size):
    """Offsets (from start) of the words loaded PC-relatively from inside [start, start+size)."""
    out = set()
    for off in range(0, size - size % 4, 4):
        a = start + off
        if (off // 4) in out:
            continue
        for t in literal_targets(word(code, base, a), a):
            if start <= t < start + size:
                out.add((t - start) // 4)
    return out


NOP = 0xE1A00000


def vfp_literal(w):
    """VLDR from a PC-relative address (a float or double constant)."""
    return (w >> 28) != 0xF and (w & 0x0F3F0E00) == 0x0D1F0A00


def code_size(code, base, start, size):
    """The size armcc gives the function's symbol.

    Alignment padding after the function (zero or NOP words nothing loads) is never part of it.
    The literal pool at the end is left out when only integer loads (LDR) read it, and kept
    when a VLDR reads a word of it. This is armcc 5.04's rule: it predicts the symbol size of all
    289 functions compiled so far (OoT3D's matched C, the N64 game's z_lib.c and src/).
    """
    pool = pool_words(code, base, start, size)
    n = size // 4
    while n > 1 and (n - 1) not in pool and word(code, base, start + (n - 1) * 4) in (0, NOP):
        n -= 1
    k = n  # the pool, with any zero word aligning it (andeq r0, r0, r0 is never armcc's code)
    while k > 1 and ((k - 1) in pool or word(code, base, start + (k - 1) * 4) == 0):
        k -= 1
    for off in range(k):
        w = word(code, base, start + off * 4)
        if vfp_literal(w) and any(k * 4 <= t - start < n * 4 for t in literal_targets(w, start + off * 4)):
            return n * 4
    return k * 4
