"""compile.py's armlink --inline rule (leaf_instruction) on hand-assembled words (no game data)."""

import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import compile as build  # noqa: E402

BX_LR = 0xE12FFF1E
NOP = 0xE1A00000


def body(*words):
    return struct.pack("<%dI" % len(words), *words)


def test_return_only_becomes_nop():
    assert build.leaf_instruction(body(BX_LR)) == NOP


def test_one_instruction_then_return_is_inlined():
    add = 0xE2800001  # add r0, r0, #1
    assert build.leaf_instruction(body(add, BX_LR)) == add


def test_two_instructions_are_not_inlined():
    assert build.leaf_instruction(body(0xE2800001, 0xE2800001, BX_LR)) is None


def test_conditional_or_branch_or_pc_sp_lr_are_not_inlined():
    assert build.leaf_instruction(body(0x02800001, BX_LR)) is None  # addeq
    assert build.leaf_instruction(body(0xEA000000, BX_LR)) is None  # b
    assert build.leaf_instruction(body(0xE8BD8000, BX_LR)) is None  # pop {pc}
    assert build.leaf_instruction(body(0xE28DD008, BX_LR)) is None  # add sp, sp, #8
    assert build.leaf_instruction(body(0xE1A0000E, BX_LR)) is None  # mov r0, lr


def test_ldm_and_stm_without_writeback_are_inlined():
    for word in (0xE880000E, 0xE8900006):  # stm r0, {r1, r2, r3}; ldm r0, {r1, r2}
        assert build.leaf_instruction(body(word, BX_LR)) == word


def test_ldm_and_stm_with_writeback_or_pc_sp_lr_are_not_inlined():
    assert build.leaf_instruction(body(0xE8A0000E, BX_LR)) is None  # stm r0!, {r1, r2, r3}
    assert build.leaf_instruction(body(0xE8BD0070, BX_LR)) is None  # pop {r4, r5, r6}
    assert build.leaf_instruction(body(0xE88D0006, BX_LR)) is None  # stm sp, {r1, r2}
    assert build.leaf_instruction(body(0xE8804002, BX_LR)) is None  # stm r0, {r1, lr}


def test_not_a_return():
    assert build.leaf_instruction(body(0xE2800001, 0xE1A00000)) is None


def test_an_offset_is_not_a_register():
    for word in (0xE1D001BE, 0xE1D009DD, 0xE5D0000E, 0xE3A0000F):  # ldrh #30, ldrsb #157, ldrb #14, mov #15
        assert build.leaf_instruction(body(word, BX_LR)) == word


def test_a_register_offset_is_a_register():
    assert build.leaf_instruction(body(0xE19000BE, BX_LR)) is None  # ldrh r0, [r0, lr]
    assert build.leaf_instruction(body(0xE790000E, BX_LR)) is None  # ldr r0, [r0, lr]
