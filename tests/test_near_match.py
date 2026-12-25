"""near_match: normalisation, candidate ranking and the exact check, on made-up code."""

import struct

import near_match as nm

BL = 0xEB000010  # bl +0x48
LDR = 0xE5901004  # ldr r1, [r0, #4]
ADD = 0xE2800001  # add r0, r0, #1
POP = 0xE8BD8010  # pop {r4, pc}
BX = 0xE12FFF1E  # bx lr


def game(functions):
    """A Game over code holding the given functions (lists of words) back to back."""
    code, rows, addr = b"", [], nm.BASE
    for words in functions:
        rows.append((addr, 4 * len(words)))
        code += struct.pack("<%dI" % len(words), *words)
        addr += 4 * len(words)
    return nm.Game(code, rows, {nm.BASE: "Named_Function"})


def test_norm_drops_offsets_and_branch_targets():
    assert nm.norm(0xE5901004) == nm.norm(0xE5901008)  # ldr r1, [r0, #4] vs #8
    assert nm.norm(0xE5901004) != nm.norm(0xE5911004)  # a different base register
    assert nm.norm(0xEB000010) == nm.norm(0xEB123456)  # bl anywhere
    assert nm.norm(0xEB000010) != nm.norm(0x0B000010)  # blne is not bl


def test_plain_name():
    assert nm.plain_name("_Z23Math3D_TriLineIntersectP5Vec3f") == "Math3D_TriLineIntersect"
    assert nm.plain_name("Actor_Kill") == "Actor_Kill"


def test_same_code_over_another_layout_scores_one():
    g = game([[LDR, ADD, BL, BX], [ADD, ADD, ADD, POP]])
    raw = [0xE5901008, ADD, 0xEB000000, BX]  # offset 8, call left to the linker
    hits = nm.best(g, raw, [nm.norm(w) for w in raw], {2}, min_ratio=0.5)
    assert hits[0][:2] == (1.0, nm.BASE)
    assert hits[0][2] is False  # the offset differs, so not exact


def test_exact_ignores_relocated_branches_only():
    g = game([[LDR, ADD, BL, BX]])
    raw = [LDR, ADD, 0xEB000000, BX]
    assert nm.exact(g, nm.BASE, raw, {2})
    assert not nm.exact(g, nm.BASE, raw, set())
    assert not nm.exact(g, nm.BASE, [LDR, ADD, 0x0B000000, BX], {2})  # blne vs bl


def test_unnamed_skips_named_candidates():
    g = game([[LDR, ADD, BX], [LDR, ADD, BX]])
    raw = [LDR, ADD, BX]
    words = [nm.norm(w) for w in raw]
    assert [a for _, a, _ in nm.best(g, raw, words, set())] == [nm.BASE, nm.BASE + 12]
    assert [a for _, a, _ in nm.best(g, raw, words, set(), unnamed=True)] == [nm.BASE + 12]


def test_exact_compares_the_literal_pool():
    # The function's code is two words; the game's pool word after it is 1e-4f.
    g = game([[LDR, BX], [0x38D1B717]])
    assert nm.exact(g, nm.BASE, [LDR, BX, 0x38D1B717], set())
    assert not nm.exact(g, nm.BASE, [LDR, BX, 0x3C03126F], set())  # 0.008f
    assert nm.exact(g, nm.BASE, [LDR, BX, 0x00000000], {2})  # a relocated pointer


def test_branch_target():
    import candidates

    # bl with offset 0 lands two words past the branch; a negative offset goes back
    assert candidates.branch_target(0x100000, 0, 0xEB000000) == 0x100008
    assert candidates.branch_target(0x100000, 1, 0xEBFFFFFE) == 0x100004


def test_wrong_pairings_come_from_the_log():
    import candidates
    import near_match

    # the log skips 0x388134 as SubS_HasReachedPoint, a wrong pairing; the runner-up is offered instead
    assert near_match.plain_name("SubS_HasReachedPoint") in candidates.wrong_pairings()[0x388134]
