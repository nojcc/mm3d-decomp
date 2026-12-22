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


def adr_target(w, addr):
    """The address an ADR (ADD/SUB rd, pc, #imm) at addr computes, else None."""
    if (w >> 28) == 0xF or (w & 0x0FFF0000) not in (0x028F0000, 0x024F0000):
        return None
    imm, rot = w & 0xFF, ((w >> 8) & 0xF) * 2
    v = ((imm >> rot) | (imm << (32 - rot))) & 0xFFFFFFFF
    return addr + 8 + v if (w & 0x0FFF0000) == 0x028F0000 else addr + 8 - v


def string_words(code, base, start, size):
    """Offsets (from start, in words) of the string literals an ADR in [start, start+size) points at, each up to
    and including the word that holds its terminating zero byte. armcc keeps such strings in the function's
    symbol, so a zero word that ends one is not padding."""
    out = set()
    end = start + size
    for off in range(0, size - size % 4, 4):
        t = adr_target(word(code, base, start + off), start + off)
        if t is None or not start <= t < end:
            continue
        nul = t
        while nul < end and code[nul - base] != 0:
            nul += 1
        if nul < end:
            out.update(range((t - start) // 4, (nul - start) // 4 + 1))
    return out


def block_words(code, base, start, size):
    """Offsets (from start, in words) of the constants an LDM in [start, start+size) reads through an ADR just
    before it. armcc copies a local array's initializer that way, from the function's literal pool."""
    out = set()
    end = start + size - size % 4
    for a in range(start, end, 4):
        t = adr_target(word(code, base, a), a)
        if t is None or not start <= t < end:
            continue
        rn = (word(code, base, a) >> 12) & 0xF
        for x in range(a + 4, min(a + 4 * 9, end), 4):
            w = word(code, base, x)
            if (w >> 28) != 0xF and (w & 0x0FDF0000) == 0x08900000 | (rn << 16):  # LDMIA rn{!}, {...}
                n = bin(w & 0xFFFF).count("1")
                out.update(k for k in range((t - start) // 4, (t - start) // 4 + n) if k < size // 4)
                break
    return out


def vfp_literal(w):
    """VLDR from a PC-relative address (a float or double constant)."""
    return (w >> 28) != 0xF and (w & 0x0F3F0E00) == 0x0D1F0A00


def code_size(code, base, start, size):
    """The size armcc gives the function's symbol.

    Alignment padding after the function (zero or NOP words nothing loads) is never part of it.
    The literal pool at the end is left out when only integer loads (LDR) read it, and kept
    when a VLDR reads a word of it. This is armcc 5.04's rule: it predicts the symbol size of all
    289 functions compiled so far (OoT3D's matched C, the N64 game's z_lib.c and src/).
    A string literal an ADR points at stays in the symbol up to its terminating zero byte, even when
    that byte is alone in the last word (0x5F3160's "disabled_ani"), and so does the rest of the pool when the
    string is followed by more of it (0x5F32B8's "main", then a word an LDR reads).
    """
    pool = pool_words(code, base, start, size)
    strings = string_words(code, base, start, size)
    n = size // 4
    while n > 1 and (n - 1) not in pool | strings and word(code, base, start + (n - 1) * 4) in (0, NOP):
        n -= 1
    k = n  # the pool, with any zero word aligning it (andeq r0, r0, r0 is never armcc's code)
    while k > 1 and (k - 1) not in strings and ((k - 1) in pool or word(code, base, start + (k - 1) * 4) == 0):
        k -= 1
    if k - 1 in strings:
        return n * 4
    for off in range(k):
        w = word(code, base, start + off * 4)
        if vfp_literal(w) and any(k * 4 <= t - start < n * 4 for t in literal_targets(w, start + off * 4)):
            return n * 4
    return k * 4


def half(code, base, addr):
    return struct.unpack_from("<H", code, addr - base)[0]


def thumb_calls(code, base, addr, size):
    """Targets of Thumb BL (to Thumb) and BLX (to ARM, word-aligned) pairs in [addr, addr+size)."""
    out = set()
    at, end = addr, addr + size
    while at + 4 <= end:
        hi, lo = half(code, base, at), half(code, base, at + 2)
        if (hi & 0xF800) == 0xF000 and (lo & 0xE800) == 0xE800:
            off = ((hi & 0x7FF) << 12) | ((lo & 0x7FF) << 1)
            if off & 0x400000:
                off -= 0x800000
            t = at + 4 + off
            if (lo & 0x1000) == 0:  # BLX
                t &= ~3
            out.add(t)
            at += 4
        else:
            at += 2
    return out


def thumb_adr_targets(code, base, addr, size):
    """Thumb code addresses a routine takes (a callback's address): adr rD, ...; adds rD, #1,
    or ldr rD, =offset; add rD, pc with an odd result (position-independent)."""
    out = set()
    for at in range(addr, addr + size - 2, 2):
        h = half(code, base, at)
        if (h & 0xF800) == 0x4800:  # ldr rD, [pc, #imm8*4]
            rd = (h >> 8) & 7
            slot = ((at + 4) & ~3) + (h & 0xFF) * 4
            for k in range(1, 4):
                x = at + 2 * k
                if x + 2 > addr + size or slot + 4 > base + len(code):
                    break
                if half(code, base, x) == 0x4478 | rd:  # add rD, pc
                    v = (word(code, base, slot) + x + 4) & 0xFFFFFFFF
                    if v & 1:
                        out.add(v & ~1)
                    break
            continue
        if (h & 0xF800) != 0xA000:  # add rD, pc, #imm8*4
            continue
        rd = (h >> 8) & 7
        v = ((at + 4) & ~3) + (h & 0xFF) * 4
        for k in range(1, 4):
            if at + 2 * k + 2 > addr + size:
                break
            if half(code, base, at + 2 * k) == (0x3001 | rd << 8):  # adds rD, #1
                out.add(v)
                break
    return out


def thumb_ends_flow(h):
    """bx rN, pop {.., pc} or an unconditional b: execution does not reach the next halfword."""
    return (h & 0xFF87) == 0x4700 or (h & 0xFF00) == 0xBD00 or 0xE000 <= h < 0xE800


def thumb_push(h):
    return (h & 0xFE00) == 0xB400


def veneer_target(w0, w1, addr):
    """add ip, pc, #n; bx ip: an ARM-to-Thumb veneer at addr, and its Thumb target."""
    if (w0 & 0xFFFFFF00) == 0xE28FC000 and w1 == 0xE12FFF1C:
        return (addr + 8 + (w0 & 0xFF)) & ~1
    return None
