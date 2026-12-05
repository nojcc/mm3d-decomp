"""The callgraph closure behind the runtime and sdk categories, and the Thumb call decoder."""

import struct

import callgraph
import runtime_library as rl


def table(arm=(), thumb=()):
    rows = [dict(address=a, size=4, code=4, thumb=False) for a in arm]
    rows += [dict(address=a, size=4, code=4, thumb=True) for a in thumb]
    return sorted(rows, key=lambda r: r["address"])


def refs(pairs):
    out = {}
    for src, dst in pairs:
        out.setdefault(dst, set()).add((src, "call"))
    return out


def test_closure_is_a_fixed_point_over_categorised_callers():
    # 1 runtime seed; 2 called by 1; 3 by 2; 4 by 3 and by the game's 9
    t = table(arm=(9,), thumb=(1, 2, 3, 4))
    cats = callgraph.closure(t, refs([(1, 2), (2, 3), (3, 4), (9, 4)]), {}, {1: "runtime"})
    assert cats == {1: "runtime", 2: "runtime", 3: "runtime"}


def test_runtime_and_sdk_callers_make_sdk_unless_thumb():
    # 5 sdk seed, 1 runtime seed; ARM 6 reached by both -> sdk; Thumb 7 reached by both -> runtime
    t = table(arm=(5, 6), thumb=(1, 7))
    r = refs([(1, 6), (5, 6), (1, 7), (5, 7)])
    cats = callgraph.closure(t, r, {}, {1: "runtime", 5: "sdk"})
    assert cats[6] == "sdk" and cats[7] == "runtime"


def test_a_data_pointer_the_barrier_or_no_reference_keeps_it_out():
    t = table(arm=(5, 6, 7, 8))
    r = refs([(5, 6), (5, 7)])
    cats = callgraph.closure(t, r, {6: 1}, {5: "sdk"}, barrier={7})
    assert cats == {5: "sdk"}


def test_thumb_bl_and_blx():
    base = rl.BASE

    def pair(at, target, blx):
        off = target - (at + 4)
        hi = 0xF000 | ((off >> 12) & 0x7FF)
        lo = (0xE800 if blx else 0xF800) | ((off >> 1) & 0x7FF)
        return struct.pack("<HH", hi, lo)

    code = pair(base, base + 0x100, False) + pair(base + 4, base + 0x204, True) + b"\0" * 0x300
    assert rl.thumb_calls(code, base, 8) == {base + 0x100, base + 0x204}
