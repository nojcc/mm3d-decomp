"""gen_functions and arm_scan.code_size: the function-table rules, on hand-assembled words."""

import os
import struct

import arm_scan
import gen_functions as g

BASE = 0x100000


def image(*words):
    return struct.pack("<%dI" % len(words), *words)


def test_leaves():
    for w in (
        0xE12FFF1E,  # bx lr
        0xE8BD8010,  # pop {r4, pc}
        0xEA000010,  # b
        0xE1A0F00E,  # mov pc, lr
        0xE49DF004,
    ):  # ldr pc, [sp], #4
        assert g.leaves(w), hex(w)
    for w in (
        0x012FFF1E,  # bxeq lr: falls through when the condition fails
        0xE8BD4010,  # pop {r4, lr}
        0xEB000010,  # bl
        0xE15F0000,
    ):  # cmp pc, r0
        assert not g.leaves(w), hex(w)


def test_computed_jump():
    assert g.computed_jump(0xE08FF100)  # add pc, pc, r0, lsl #2
    assert g.computed_jump(0x979FF100)  # ldrls pc, [pc, r0, lsl #2]
    assert not g.computed_jump(0xE49DF004)  # ldr pc, [sp], #4: a return
    assert not g.computed_jump(0xE1A0F00E)  # mov pc, lr: a return
    assert not g.computed_jump(0xE12FFF1E)  # bx lr


def test_jump_tables():
    code = image(
        0x979FF100,  # 100000 ldrls pc, [pc, r0, lsl #2]
        0xEA000003,  # 100004 b 100018 (default)
        0x00100010,  # 100008 case 0
        0x00100014,  # 10000c case 1
        0xE12FFF1E,  # 100010
        0xE12FFF1E,  # 100014
        0xE12FFF1E,
    )  # 100018
    words, cases = g.jump_tables(code, BASE, BASE + len(code))
    assert words == {0x100008, 0x10000C}
    assert cases == {0x100010, 0x100014}


def test_an_entry_between_a_switch_and_its_last_case_is_merged(monkeypatch):
    monkeypatch.setattr(g, "named_addresses", lambda: set())
    code = image(
        0x979FF100,  # 100000 ldrls pc, [pc, r0, lsl #2]
        0xEA000005,  # 100004 b 100020 (default)
        0x00100010,  # 100008 case 0
        0x0010001C,  # 10000c case 1
        0xEA000000,  # 100010 b 100018
        0xE1A00000,  # 100014
        0xE12FFF1E,  # 100018 a block both cases jump to
        0xEAFFFFFD,  # 10001c b 100018
        0xE12FFF1E,  # 100020
    )
    hi = BASE + len(code)
    assert g.merge_switch_middles(code, BASE, hi, [0x100000, 0x100018, 0x100020], {}) == [0x100000, 0x100020]
    # not when a BL calls it, nor when the jump is not in the piece before
    called = {0x100018: True}
    assert g.merge_switch_middles(code, BASE, hi, [0x100000, 0x100018], called) == [0x100000, 0x100018]
    assert g.merge_switch_middles(code, BASE, hi, [0x100000, 0x100010, 0x100018], {0x100010: True}) == [
        0x100000,
        0x100010,
        0x100018,
    ]


def test_code_size_leaves_out_an_integer_pool():
    code = image(
        0xE59F0000,  # ldr r0, [pc] -> 100008
        0xE12FFF1E,  # bx lr
        0x00123456,
    )  # pool
    assert arm_scan.code_size(code, BASE, BASE, 12) == 8


def test_code_size_keeps_a_float_pool():
    code = image(
        0xED9F0A00,  # vldr s0, [pc] -> 100008
        0xE12FFF1E,  # bx lr
        0x3F800000,
    )  # pool: 1.0f
    assert arm_scan.code_size(code, BASE, BASE, 12) == 12


def test_code_size_drops_alignment_padding():
    code = image(0xED9F0A00, 0xE12FFF1E, 0x3F800000, 0xE1A00000)  # NOP padding before the next function
    assert arm_scan.code_size(code, BASE, BASE, 16) == 12


def fallthrough(code, entries, named, monkeypatch):
    monkeypatch.setattr(g, "named_addresses", lambda: set(named))
    rows = dict.fromkeys(entries, False)
    return g.merge_fallthrough(code, BASE, list(entries), rows, {})


def test_a_named_function_keeps_the_add_before_its_push(monkeypatch):
    code = image(
        0xE2800010,  # 100000 add r0, r0, #16
        0xE92D4010,  # 100004 push {r4, lr}: Ghidra's entry
        0xE2400010,  # 100008 sub r0, r0, #16
        0xE8BD8010,  # 10000c pop {r4, pc}
    )
    assert fallthrough(code, [BASE, BASE + 4], {BASE}, monkeypatch) == [BASE]
    # unnamed, it can be a this-adjusting thunk in front of its target: two pieces
    assert fallthrough(code, [BASE, BASE + 4], (), monkeypatch) == [BASE, BASE + 4]
    assert fallthrough(code, [BASE, BASE + 4], {BASE, BASE + 4}, monkeypatch) == [BASE, BASE + 4]


def test_a_named_functions_early_return_stays_with_its_push(monkeypatch):
    words = [
        0xE35C0002,  # 100000 cmp ip, #2
        0x1A000001,  # 100004 bne 100010
        0xE5C03296,  # 100008 strb r3, [r0, #0x296]
        0xE12FFF1E,  # 10000c bx lr
        0xE92D4010,  # 100010 push {r4, lr}: Ghidra's entry
        0xE8BD8010,  # 100014 pop {r4, pc}
    ]
    assert fallthrough(image(*words), [BASE, BASE + 16], {BASE}, monkeypatch) == [BASE]
    assert fallthrough(image(*words), [BASE, BASE + 16], (), monkeypatch) == [BASE, BASE + 16]
    # a second branch: the piece is a function of its own that leaves for the next one, as __aeabi_idivmod does
    words[0] = 0x0A000001  # beq 10000c
    assert fallthrough(image(*words), [BASE, BASE + 16], {BASE}, monkeypatch) == [BASE, BASE + 16]


def test_a_tail_call_stays_with_its_pop(monkeypatch):
    code = image(
        0xE92D4010,  # 100000 push {r4, lr}
        0xE1A00004,  # 100004
        0xE8BD4010,  # 100008 pop {r4, lr}
        0xEA000010,  # 10000c b: Ghidra's entry
    )
    assert fallthrough(code, [BASE, BASE + 12], (), monkeypatch) == [BASE]


def test_held_names_are_named_and_inside_the_piece_they_say():
    table = [
        int(line.split(",")[0], 16) for line in open(os.path.join(g.REPO, "config/us/functions.csv")).readlines()[1:]
    ]
    for a, where in g.HELD_NAMES.items():
        assert a not in table
        assert max(t for t in table if t < a) == int(where.rsplit("0x", 1)[1], 16), where
    assert not set(g.HELD_NAMES) & g.named_addresses()


def test_a_called_nop_joins_the_next_function_unless_that_is_named(monkeypatch):
    code = image(0xE1A00000, 0xE12FFF1E)  # `b <next>` that --branchnop made a NOP, then bx lr
    entries, rows, calls = [BASE, BASE + 4], {BASE: False, BASE + 4: False}, {BASE: True}
    monkeypatch.setattr(g, "named_addresses", lambda: {BASE})
    assert g.merge_called_nops(code, BASE, entries, rows, calls, set()) == [BASE]
    monkeypatch.setattr(g, "named_addresses", lambda: {BASE, BASE + 4})
    assert g.merge_called_nops(code, BASE, entries, rows, calls, set()) == [BASE, BASE + 4]


def test_a_lone_nop_is_a_function_only_where_a_pointer_reaches_it():
    code = image(0xE1A00000, 0xE12FFF1E)  # a vtable slot's `b <next>` that --branchnop made a NOP, then bx lr
    assert g.classify(code, BASE, BASE, 4, False, (), {BASE}) == "func"
    assert g.classify(code, BASE, BASE, 4, False, (), ()) == "pad"
    assert g.classify(image(0), BASE, BASE, 4, False, (), {BASE}) == "pad"  # a zero word is not code


def test_thumb_code_behind_an_arm_functions_pool_is_a_piece_when_thumb_code_calls_it():
    words = [
        0xE59F0000,  # ldr r0, [pc, #0]: the word at 0x8
        0xE12FFF1E,  # bx lr
        0x00001234,  # the literal pool
        0xBD10B510,  # Thumb: push {r4, lr}; pop {r4, pc}
        0xFFFCF7FF,  # Thumb: bl 0xc
    ]
    code = b"".join(w.to_bytes(4, "little") for w in words)
    bounds = [(0, 0x10), (0x10, 0x14)]
    assert g.thumb_behind_arm(code, 0, bounds, {0: False, 0x10: True}) == {0xC}
    assert g.thumb_behind_arm(code, 0, bounds, {0: False, 0x10: False}) == set()
