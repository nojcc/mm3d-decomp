"""runtime_library: the tiers, and the Thumb call decoder."""

import collections
import struct

import runtime_library as rl


def graph(callers, ptr_from=None, ptr_data=None, arm=()):
    thumb = sorted(set(callers) | {x for v in callers.values() for x in v} - set(arm))
    rows = [dict(address=a, size=4, code=4, thumb=a not in arm) for a in sorted(set(thumb) | set(arm))]
    return dict(
        thumb=[r for r in rows if r["thumb"]],
        by_addr={r["address"]: r for r in rows},
        callers=collections.defaultdict(set, {k: set(v) for k, v in callers.items()}),
        callees=collections.defaultdict(set),
        ptr_from=collections.defaultdict(set, ptr_from or {}),
        ptr_data=collections.defaultdict(int, ptr_data or {}),
    )


def test_internal_is_a_fixed_point_over_library_callers():
    # 1 named; 2 called by 1; 3 called by 2; 4 called by 3 and by the game's 9
    a = graph({2: {1}, 3: {2}, 4: {3, 9}}, arm=(9,))
    tiers = rl.classify(a, {1: ("name", "evidence")})
    assert tiers == {1: "named", 2: "internal", 3: "internal", 4: "unknown"}


def test_a_data_pointer_or_no_reference_keeps_it_unknown():
    a = graph({2: {1}, 3: set()}, ptr_data={2: 1})
    tiers = rl.classify(a, {1: ("name", "evidence")})
    assert tiers[2] == "unknown" and tiers[3] == "unknown"


def test_thumb_bl_and_blx():
    base = rl.BASE

    # at base: bl to base+0x100 (Thumb); at base+4: blx to base+0x204 (ARM, word-aligned)
    def pair(at, target, blx):
        off = target - (at + 4)
        hi = 0xF000 | ((off >> 12) & 0x7FF)
        lo = (0xE800 if blx else 0xF800) | ((off >> 1) & 0x7FF)
        return struct.pack("<HH", hi, lo)

    code = pair(base, base + 0x100, False) + pair(base + 4, base + 0x204, True) + b"\0" * 0x300
    assert rl.thumb_calls(code, base, 8) == {base + 0x100, base + 0x204}
