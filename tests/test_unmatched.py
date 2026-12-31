"""unmatched.py: the functions not placed, with the file that has C for each."""

import csv
import os

import unmatched

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def rows(name):
    with open(os.path.join(ROOT, "config", "us", name)) as f:
        return list(csv.DictReader(f))


def test_context_units_reads_only_unplaced_pieces():
    lines = [
        "  .b_00100000 0x00100000 : { base.o(.b_00100000) }\n",
        "  .c_00100014 0x00100014 : { obj/src/game/a.o(i.Placed) }\n",
        "  .z_006b1000 0x006b1000 (NOLOAD) : { obj/src/game/a.o(.bss) }\n",
        "  .x_00100020 0x00100020 (NOLOAD) : { obj/src/game/a.o(i.Foo_Bar) }\n",
        "  .x_00100030 0x00100030 (NOLOAD) : { link/src/game/b.o(i._ZN3Foo3BarEv) }\n",
        "  .x_00100030 0x00100030 (NOLOAD) : { obj/src/game/c.o(i._ZN3Foo3BarEv) }\n",
    ]
    assert unmatched.context_units(lines) == {0x100020: "src/game/a", 0x100030: "src/game/b"}


def test_render_leaves_out_placed_functions():
    text = unmatched.render([0x30, 0x10, 0x20], {0x20: ()}, {0x10: "Foo"}, {0x30: "src/game/a", 0x20: "src/game/a"})
    assert text == "address,name,unit\n00000010,Foo,\n00000030,FUN_00000030,src/game/a\n"


def test_the_two_lists_cover_every_function_once():
    functions = [r["address"] for r in rows("functions.csv") if r["kind"] == "func"]
    listed = [r["address"] for r in rows("matched.csv")] + [r["address"] for r in rows("unmatched.csv")]
    assert sorted(listed) == functions
