"""arm_scan: branch and literal decoding on hand-assembled words (no game data)."""

import struct

import arm_scan

BASE = 0x100000


def image(*words):
    return struct.pack("<%dI" % len(words), *words)


def test_bl_forward_and_back():
    assert arm_scan.branch_target(0xEB000002, 0x100004) == (0x100014, True, False)
    assert arm_scan.branch_target(0xEBFFFFFE, 0x100008) == (0x100008, True, False)


def test_conditional_b_is_not_a_link():
    assert arm_scan.branch_target(0x1A000000, 0x100000) == (0x100008, False, False)


def test_blx_immediate_sets_halfword():
    t, link, blx = arm_scan.branch_target(0xFB000000, 0x100000)
    assert (t, link, blx) == (0x10000A, True, True)


def test_not_a_branch():
    assert arm_scan.branch_target(0xE12FFF1E, 0x100000) is None


def test_ldr_literal_up_and_down():
    assert arm_scan.literal_targets(0xE59F0004, 0x100000) == (0x10000C,)
    assert arm_scan.literal_targets(0xE51F0004, 0x100000) == (0x100004,)


def test_vldr_double_reads_two_words():
    assert arm_scan.literal_targets(0xED9F0B02, 0x100000) == (0x100010, 0x100014)


def test_unconditional_space_is_not_a_load():
    assert arm_scan.literal_targets(0xF59F0004, 0x100000) == ()


def test_code_size_drops_pool_and_zero_padding():
    code = image(
        0xE59F0004,  # ldr r0, [pc, #4] -> 0x10000C
        0xE12FFF1E,  # bx lr
        0x00000000,  # padding
        0x12345678,
    )  # pool
    assert arm_scan.pool_words(code, BASE, BASE, 16) == {3}
    assert arm_scan.code_size(code, BASE, BASE, 16) == 8


def test_code_size_keeps_the_pool_after_an_inline_string():
    code = image(
        0xE28F0008,  # add r0, pc, #8 -> 0x100010
        0xE59F100C,  # ldr r1, [pc, #12] -> 0x100018
        0xEAFFFFFC,  # b
        0xE12FFF1E,  # bx lr
        0x6E69616D,  # "main"
        0x00000000,  # its terminating zero
        0x12345678,  # the pool word the ldr reads
    )
    assert arm_scan.string_words(code, BASE, BASE, 28) == {4, 5}
    assert arm_scan.code_size(code, BASE, BASE, 28) == 28


def test_block_words_are_the_constants_an_ldm_reads():
    code = image(
        0xE28F3010,  # add r3, pc, #16 -> 0x100018
        0xE1A04001,  # mov r4, r1
        0xE893000F,  # ldm r3, {r0, r1, r2, r3}
        0xE88D000F,  # stm sp, {r0, r1, r2, r3}
        0xE8940003,  # ldm r4, {r0, r1}: not through the ADR
        0xE12FFF1E,  # bx lr
        0x00020000,
        0x00000002,
        0x02000000,
        0x00000002,
        0x3F800000,
    )
    assert arm_scan.block_words(code, BASE, BASE, 44) == {6, 7, 8, 9}
    assert arm_scan.block_words(code[:24], BASE, BASE, 24) == set()
