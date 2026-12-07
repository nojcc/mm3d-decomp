"""float_copies.py: find the three register-class choices the game's compiler makes and armcc 5.04 b82 never does.

docs/compiler.md ("Pure float copies"). A function with any of them cannot match with b82, so tools/candidates.py
rank marks it blocked by the compiler and ranks it below the rest; tools/probes/float_copy.py --sites counts them.

  core-copy    an f32 field copied with LDR/STR through a core register (b82 copies it with VLDR/VSTR)
  struct-vfp   a float struct copied with VLDMIA/VSTMIA (b82 copies it with LDM/STM, saving registers to do so)
  int-vfp      an integer stack argument loaded into a VFP register and only stored from there (b82 keeps it in a
               core register or spills it). Under the build's hard-float calling convention a float argument
               arrives in s0-s15, so an argument read from the caller's stack is an integer or a pointer.

A **core-register float copy** is an LDR from [Rn, #imm] whose register is then stored (STR) within the next nine
instructions with no branch and no other write to the register between, where the same function also reads
[Rn, #imm] with VLDR, so the field is a float, or (actor_field_copies) where both fields are f32 fields of Actor
reached through the function's first argument (or one of them and a stack slot), or loaded off another Actor and stored to a field of the function's own, so
the Actor's layout types them. A **pure VFP copy** is a VLDR whose register is stored (VSTR) with no VFP instruction reading it first.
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


# The f32 fields of Actor (include/z3Dactor.h): home, world and focus positions, scale, velocity, speed, gravity,
# terminalVelocity, floorHeight, depthInWater, the three player distances, projectedPos and projectedW, the three
# culling floats and prevPos.
ACTOR_SIZE = 0x1F8  # MM3D's Actor; an actor's own fields follow it
ACTOR_F32 = frozenset(
    [0x08, 0x0C, 0x10, 0x24, 0x28, 0x2C, 0x3C, 0x40, 0x44]
    + list(range(0x58, 0x7C, 4))
    + [0x88, 0x8C, 0x98, 0x9C, 0xA0]
    + list(range(0xF0, 0x118, 4))
)


def _arg0_bases(ws):
    """The registers holding the function's first argument: r0 until something writes it, and each callee-saved
    register a MOV copies r0 into before the first call. In an actor's functions the first argument is the actor."""
    saved = set()
    for w in ws:
        if (w >> 25) & 7 == 5:
            break
        if w & 0xFFFF0FFF == 0xE1A00000 and 4 <= (w >> 12) & 15 <= 11:  # MOV rd, r0
            saved.add((w >> 12) & 15)
    return saved


def _overwrites(w, r):
    """Whether an instruction other than a store may write core register r: a load into it (LDR, LDRH, LDRB,
    LDM), a data-processing or multiply instruction with r as its destination, or a VMOV or MRC into it. A
    loaded field is not copied when its register is overwritten before the store, as when EnLookNuts_RunToPlayer
    compares xzDistToPlayer in r0 and then stores a 0 from r0."""
    cond = w >> 28
    if cond == 15:
        return False
    op = (w >> 25) & 7
    if op in (0, 1):
        if op == 0 and (w >> 4) & 0xF == 9 and not (w >> 23) & 3:  # MUL, MLA
            return (w >> 16) & 15 == r
        if op == 0 and (w >> 7) & 1 and (w >> 4) & 1:  # LDRH, LDRSH, LDRSB, LDRD
            return bool((w >> 20) & 1) and (w >> 12) & 15 == r
        dp = (w >> 21) & 15
        if 8 <= dp <= 11:  # TST, TEQ, CMP, CMN (or MRS, MSR, BX)
            return (w >> 20) & 1 == 0 and dp in (8, 10) and (w >> 12) & 15 == r  # MRS
        return (w >> 12) & 15 == r
    if op in (2, 3):
        return bool((w >> 20) & 1) and (w >> 12) & 15 == r
    if op == 4:
        return bool((w >> 20) & 1) and bool((w >> r) & 1)
    if op == 7 and (w >> 24) & 1 == 0 and (w >> 4) & 1 and (w >> 20) & 1:  # VMOV core <- single, MRC
        return (w >> 12) & 15 == r
    return False


def _writes_r0(w):
    """Whether an instruction may write r0: a call, a load into r0, or a data-processing instruction with Rd r0."""
    if (w >> 25) & 7 == 5:
        return True
    if (w >> 26) & 3 == 1:
        return (w >> 20) & 1 and (w >> 12) & 15 == 0
    if (w >> 26) & 3 == 0 and not (w >> 4) & 0x9 == 0x9:
        op = (w >> 21) & 15
        return op not in (8, 9, 10, 11) and (w >> 12) & 15 == 0
    return (w >> 25) & 7 == 4 and (w >> 20) & 1 and w & 1  # LDM into r0


def actor_field_copies(ws):
    """LDRs of an f32 field of an Actor (ACTOR_F32) whose register is stored to another f32 field of the function's
    actor (off the first argument), or to the stack (a local Vec3f) when the load was off the function's actor too,
    within the next nine instructions with no branch between: a float copied through a core register, typed by the
    Actor's layout where no VLDR in the function reads the field. The load may be off another actor, such as the
    parent whose world.pos EnCrow_FlyIdle copies to its home.pos."""
    saved = _arg0_bases(ws)
    r0, n = True, 0
    for i, w in enumerate(ws):
        x = _ldst(w)
        base = (w >> 16) & 15
        # the other way: a field of the actor's own struct past the Actor, loaded off the function's actor and stored
        # to one of the Actor's f32 fields on it, such as the position EnSuttari's func_80BACD2C puts back in
        # world.pos
        if x and x[0] == "l" and (w >> 23) & 1 and (w & 0xFFF) >= ACTOR_SIZE and base in saved:
            for v in ws[i + 1 : i + 10]:
                y = _ldst(v)
                if y and y[0] == "s" and y[1] == x[1]:
                    if (v >> 23) & 1 and (v & 0xFFF) in ACTOR_F32 and (v >> 16) & 15 in saved:
                        n += 1
                    break
                if (v >> 25) & 7 == 5 or _overwrites(v, x[1]):
                    break
        if x and x[0] == "l" and (w >> 23) & 1 and (w & 0xFFF) in ACTOR_F32 and base != 15:
            own = base in saved or (base == 0 and r0)
            for v in ws[i + 1 : i + 10]:
                y = _ldst(v)
                vb = (v >> 16) & 15
                if y and y[0] == "s" and y[1] == x[1]:
                    to_own = (v & 0xFFF) in ACTOR_F32 and (vb in saved or (vb == 0 and r0))
                    # a field of the actor's own struct past the Actor, such as EnBigpo's savedHeight (0x7E4) that
                    # EnBigpo_SetupIdleFlying copies world.pos.y to: past VLDR's reach, so nothing VLDRs it there
                    to_sub = (v & 0xFFF) >= ACTOR_SIZE and vb in saved
                    if (v >> 23) & 1 and (
                        (own and (vb == 13 or to_sub or (to_own and (v & 0xFFF) != (w & 0xFFF) and vb in saved)))
                        or (not own and to_own and vb != base)
                    ):
                        n += 1
                    break
                if (v >> 25) & 7 == 5 or _overwrites(v, x[1]):
                    break
        if r0 and _writes_r0(w):
            r0 = False
    return n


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
                if (v >> 25) & 7 == 5 or _overwrites(v, x[1]):
                    break
    return core, vfp


def _vldmstm(w):
    """('l' or 's', Rn, first S register, count) for a VLDMIA/VSTMIA of single registers without writeback, else
    None."""
    if (w >> 25) & 7 == 6 and (w >> 8) & 0xF == 0xA and not (w >> 24) & 1 and (w >> 23) & 1 and not (w >> 21) & 1:
        n = w & 0xFF
        if n >= 2:
            return ("l" if (w >> 20) & 1 else "s"), (w >> 16) & 15, _sreg(w, 12), n
    return None


def _vfp_data(w):
    """A VFP data-processing or register-transfer instruction (not a load or store)."""
    return (w >> 24) & 0xF == 0xE and (w >> 9) & 7 == 5


def struct_copies(ws):
    """VLDMIA of two or more single registers whose registers are stored by a VLDMIA's partner VSTMIA within six
    instructions, with no VFP data-processing instruction between."""
    n = 0
    for i, w in enumerate(ws):
        x = _vldmstm(w)
        if not x or x[0] != "l":
            continue
        for v in ws[i + 1 : i + 7]:
            y = _vldmstm(v)
            if y and y[0] == "s" and y[2:] == x[2:]:
                n += 1
                break
            if _vfp_data(v) or (v >> 25) & 7 == 5:
                break
    return n


def _frame_step(w):
    """The bytes an instruction of the prologue moves sp down by, or None if it does not."""
    if w & 0x0FFF0000 == 0x092D0000:  # STMDB sp!, {...} (PUSH)
        return 4 * bin(w & 0xFFFF).count("1")
    if w & 0x0FBF0F00 == 0x0D2D0B00:  # VPUSH {d...}
        return 4 * (w & 0xFF)
    if w & 0x0FBF0F00 == 0x0D2D0A00:  # VPUSH {s...}
        return 4 * (w & 0xFF)
    if w & 0x0FFFF000 == 0x024DD000:  # SUB sp, sp, #imm
        rot, imm = (w >> 8) & 15, w & 0xFF
        return ((imm >> (2 * rot)) | (imm << (32 - 2 * rot))) & 0xFFFFFFFF
    if w & 0x0FFF0FFF == 0x052D0004:  # STR rX, [sp, #-4]! (a one-register PUSH)
        return 4
    return None


def int_vfp_copies(ws):
    """VLDRs of a single register from the caller's stack (an offset past the frame the prologue built), whose
    register is only ever stored afterwards in the function."""
    frame, n = 0, 0
    for i, w in enumerate(ws):
        step = _frame_step(w)
        if step is not None:
            frame += step
            continue
        x = _vldst(w)
        if not x or x[0] != "l" or (w >> 16) & 15 != 13 or not (w >> 23) & 1:
            continue
        if (w & 0xFF) * 4 < frame:
            continue
        reg, stored = x[1], False
        for v in ws[i + 1 :]:
            y = _vldst(v)
            if y and y[0] == "s" and y[1] == reg:
                stored = True
                continue
            if reg in _vreads(v) or (y and y[1] == reg) or reg in _vwrites(v):
                stored = stored and reg not in _vreads(v)
                break
        n += stored
    return n


PATTERNS = ("core-copy", "struct-vfp", "int-vfp")


def patterns(img, addr, code_size):
    """{pattern: sites} for the ARM function at addr with code_size bytes of code, patterns with no site left out."""
    ws = struct.unpack_from("<%dI" % (code_size // 4), img, addr - BASE)
    out = {
        "core-copy": max(scan(img, addr, code_size)[0], actor_field_copies(ws)),
        "struct-vfp": struct_copies(ws),
        "int-vfp": int_vfp_copies(ws),
    }
    return {k: v for k, v in out.items() if v}


def blocked_functions(img, functions):
    """{address: {pattern: sites}} for every (address, code size) given that has at least one pattern."""
    out = {}
    for a, c in functions:
        p = patterns(img, a, c)
        if p:
            out[a] = p
    return out


def core_copy_functions(img, functions):
    """{address: core-register float copies} for every (address, code size) given that has at least one."""
    out = {}
    for a, c in functions:
        n = max(scan(img, a, c)[0], actor_field_copies(struct.unpack_from("<%dI" % (c // 4), img, a - BASE)))
        if n:
            out[a] = n
    return out
