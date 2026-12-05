"""gen_functions and arm_scan.code_size: the function-table rules, on hand-assembled words."""
import struct

import arm_scan
import gen_functions as g

BASE = 0x100000


def image(*words):
    return struct.pack("<%dI" % len(words), *words)


def test_leaves():
    for w in (0xE12FFF1E,   # bx lr
              0xE8BD8010,   # pop {r4, pc}
              0xEA000010,   # b
              0xE1A0F00E,   # mov pc, lr
              0xE49DF004):  # ldr pc, [sp], #4
        assert g.leaves(w), hex(w)
    for w in (0x012FFF1E,   # bxeq lr: falls through when the condition fails
              0xE8BD4010,   # pop {r4, lr}
              0xEB000010,   # bl
              0xE15F0000):  # cmp pc, r0
        assert not g.leaves(w), hex(w)


def test_computed_jump():
    assert g.computed_jump(0xE08FF100)      # add pc, pc, r0, lsl #2
    assert g.computed_jump(0x979FF100)      # ldrls pc, [pc, r0, lsl #2]
    assert not g.computed_jump(0xE49DF004)  # ldr pc, [sp], #4: a return
    assert not g.computed_jump(0xE1A0F00E)  # mov pc, lr: a return
    assert not g.computed_jump(0xE12FFF1E)  # bx lr


def test_jump_tables():
    code = image(0x979FF100,   # 100000 ldrls pc, [pc, r0, lsl #2]
                 0xEA000003,   # 100004 b 100018 (default)
                 0x00100010,   # 100008 case 0
                 0x00100014,   # 10000c case 1
                 0xE12FFF1E,   # 100010
                 0xE12FFF1E,   # 100014
                 0xE12FFF1E)   # 100018
    words, cases = g.jump_tables(code, BASE, BASE + len(code))
    assert words == {0x100008, 0x10000C}
    assert cases == {0x100010, 0x100014}


def test_code_size_leaves_out_an_integer_pool():
    code = image(0xE59F0000,   # ldr r0, [pc] -> 100008
                 0xE12FFF1E,   # bx lr
                 0x00123456)   # pool
    assert arm_scan.code_size(code, BASE, BASE, 12) == 8


def test_code_size_keeps_a_float_pool():
    code = image(0xED9F0A00,   # vldr s0, [pc] -> 100008
                 0xE12FFF1E,   # bx lr
                 0x3F800000)   # pool: 1.0f
    assert arm_scan.code_size(code, BASE, BASE, 12) == 12


def test_code_size_drops_alignment_padding():
    code = image(0xED9F0A00, 0xE12FFF1E, 0x3F800000,
                 0xE1A00000)   # NOP padding before the next function
    assert arm_scan.code_size(code, BASE, BASE, 16) == 12
