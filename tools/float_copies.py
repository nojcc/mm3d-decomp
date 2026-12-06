"""float_copies.py: find where the game copies a float through a core register, which armcc 5.04 b82 never does.

docs/compiler.md ("Pure float copies"): where the game only moves an f32, it copies it with LDR/STR through a core
register; 5.04 b82 copies with VLDR/VSTR under every option, so a function with such a copy cannot match. Used by
tools/probes/float_copy.py --sites and tools/candidates.py rank (which ranks those functions below the rest).

A **core-register float copy** is an LDR from [Rn, #imm] whose register is then stored (STR) within the next nine
instructions with no branch between, where the same function also reads [Rn, #imm] with VLDR, so the field is a
float. A **pure VFP copy** is a VLDR whose register is stored (VSTR) with no VFP instruction reading it first.
"""

import struct

BASE = 0x100000


def _sreg(w, pos):
    """A single-precision register field: Vd (bits 12, 22), Vn (16, 7) or Vm (0, 5)."""
    return ((w >> pos) & 15) * 2 + ((w >> {12: 22, 16: 7, 0: 5}[pos]) & 1)


def _vldst(w):
    """('l' or 's', Sd) for a VLDR/VSTR of a single register off a base register, else None."""
    if (w >> 24) & 0xF == 0xD and (w >> 8) & 0xF == 0xA and not (w >> 21) & 1 and (w >> 16) & 15 != 15:
        return ("l" if (w >> 20) & 1 else "s"), _sreg(w, 12)
    return None


def _vreads(w):
    if (w >> 24) & 0xF == 0xE and (w >> 8) & 0xF == 0xA:
        if (w >> 4) & 1:  # VMOV core <- single reads Vn
            return {_sreg(w, 16)} if (w >> 20) & 1 and (w >> 21) & 7 == 0 else set()
        return {_sreg(w, 16), _sreg(w, 0)}
    return set()


def _vwrites(w):
    if (w >> 24) & 0xF == 0xE and (w >> 8) & 0xF == 0xA:
        if not (w >> 4) & 1:
            return {_sreg(w, 12)}
        if not (w >> 20) & 1 and (w >> 21) & 7 == 0:
            return {_sreg(w, 16)}
    return set()


def _ldst(w):
    """('l' or 's', Rd) for an LDR/STR word with an immediate offset off a base register (not pc), else None."""
    if (w >> 26) & 3 == 1 and not (w >> 25) & 1 and (w >> 24) & 1 and not (w >> 22) & 1 and not (w >> 21) & 1:
        if (w >> 16) & 15 != 15:
            return ("l" if (w >> 20) & 1 else "s"), (w >> 12) & 15
    return None


def scan(img, addr, code_size):
    """(core-register float copies, pure VFP copies) in the ARM function at addr with code_size bytes of code."""
    ws = struct.unpack_from("<%dI" % (code_size // 4), img, addr - BASE)
    vloads = {((v >> 16) & 15, (v & 0xFF) * 4) for v in ws if (_vldst(v) or ("",))[0] == "l" and (v >> 23) & 1}
    core = vfp = 0
    for i, w in enumerate(ws):
        x = _vldst(w)
        if x and x[0] == "l":
            n, stored = x[1], False
            for v in ws[i + 1 : i + 10]:
                y = _vldst(v)
                if y and y[0] == "s" and y[1] == n:
                    stored = True
                    continue
                if n in _vreads(v):
                    stored = False
                    break
                if (y and y[1] == n) or n in _vwrites(v) or (v >> 25) & 7 == 5:
                    break
            vfp += stored
        x = _ldst(w)
        if x and x[0] == "l" and (w >> 23) & 1 and ((w >> 16) & 15, w & 0xFFF) in vloads:
            for v in ws[i + 1 : i + 10]:
                y = _ldst(v)
                if y and y[0] == "s" and y[1] == x[1]:
                    core += 1
                    break
                if (v >> 25) & 7 == 5:
                    break
    return core, vfp


def core_copy_functions(img, functions):
    """{address: core-register float copies} for every (address, code size) given that has at least one."""
    out = {}
    for a, c in functions:
        n = scan(img, a, c)[0]
        if n:
            out[a] = n
    return out
