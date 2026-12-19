"""targets: the objdiff target for a function relocates like armcc's output."""

import struct

import targets

BASE = 0x100000
CODE = struct.pack(
    "<6I",
    0xE92D4010,  # 100000 push {r4, lr}
    0xEB000002,  # 100004 bl 100014
    0xE59F0000,  # 100008 ldr r0, [pc] -> 100010
    0xE8BD8010,  # 10000c pop {r4, pc}
    0x00100014,  # 100010 pool: pointer to the function at 100014
    0xE12FFF1E,
)  # 100014 bx lr
ROWS = {
    0x100000: dict(size=0x14, code=0x10, thumb=False, kind="func"),
    0x100014: dict(size=4, code=4, thumb=False, kind="func"),
}


def make(names=None):
    return targets.Targets("/r", "us", CODE, BASE, ROWS, names or {"Func_A": 0x100000}, {})


def test_call_and_pointer_become_symbols():
    asm = make().function_asm(0x100000)
    assert "Func_A:" in asm
    assert "\tbl FUN_00100014" in asm
    assert "\t.word FUN_00100014" in asm
    assert "\t.size Func_A, 16" in asm
    assert '\t.section i.Func_A,"ax",%progbits' in asm


def test_other_words_are_kept_verbatim():
    asm = make().function_asm(0x100000)
    assert "\t.inst 0xe92d4010" in asm and "\t.inst 0xe8bd8010" in asm


def test_units_put_unmatched_functions_in_ranges():
    units = make().units([("src/a", "src/a.cpp", "a.o", [0x100000])])
    assert units[0][0] == "src/a"
    assert units[1] == ("asm/text_100000", None, None, [0x100014])


def test_padding_is_left_out():
    rows = dict(ROWS)
    rows[0x100014] = dict(size=4, code=4, thumb=False, kind="pad")
    t = targets.Targets("/r", "us", CODE, BASE, rows, {}, {})
    assert t.units([]) == [("asm/text_100000", None, None, [0x100000])]


def test_categories_get_their_own_units():
    t = targets.Targets("/r", "us", CODE, BASE, ROWS, {}, {}, {0x100014: "runtime"})
    units = t.units([])
    assert units == [
        ("asm/text_100000", None, None, [0x100000]),
        ("asm/runtime/text_100000", None, None, [0x100014]),
    ]
    assert [t.unit_category(u[0]) for u in units] == ["game", "runtime"]
    assert t.unit_category("src/game/z_lib") == "game"


def test_a_cpp_function_is_named_by_its_mangled_symbol():
    names = {"AnimPlayerList_Update": 0x100000, "_ZN14AnimPlayerList6UpdateEv": 0x100000}
    assert make(names).fname(0x100000) == "_ZN14AnimPlayerList6UpdateEv"


def test_a_source_unit_takes_the_category_its_functions_share():
    t = targets.Targets("/r", "us", CODE, BASE, ROWS, {}, {}, {0x100014: "sdk"})
    assert t.unit_category("src/game/a", [0x100014]) == "sdk"
    assert t.unit_category("src/game/a", [0x100000, 0x100014]) == "game"
