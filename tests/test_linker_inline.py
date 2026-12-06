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


def test_not_a_return():
    assert build.leaf_instruction(body(0xE2800001, 0xE1A00000)) is None
