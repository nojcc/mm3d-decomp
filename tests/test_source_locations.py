"""tools/source_locations.py: the decoder, the scan, and the committed files' consistency."""

import csv
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import source_locations as S  # noqa: E402


def test_arm_literal():
    # ldr r2, [pc, #0x40] at 0x100000 reads 0x100048; with U clear, 0x100008 - 0x40.
    code = struct.pack("<II", 0xE59F2040, 0xE51F2040)
    assert S.arm_literal(code, 0x100000) == 0x100048
    assert S.arm_literal(code, 0x100004) == 0x100004 + 8 - 0x40
    assert S.arm_literal(struct.pack("<I", 0xE5912040), 0x100000) is None  # ldr r2, [r1, #0x40]


def test_thumb_literal():
    code = struct.pack("<HH", 0x4A02, 0x4A02)  # ldr r2, [pc, #8]
    assert S.thumb_literal(code, 0x100000) == 0x10000C
    assert S.thumb_literal(code, 0x100002) == 0x10000C  # pc is aligned down
    assert S.thumb_literal(struct.pack("<H", 0x6808), 0x100000) is None


def test_scan(tmp_path):
    # A function that loads a pool word pointing at a location string.
    text = struct.pack("<II", 0xE59F2000, 0xE12FFF1E)  # ldr r2, [pc, #0]; bx lr
    string = b"\x00\x00\x00\x00C:\\src\\Foo_Bar.cpp(42)\x00"
    pool = struct.pack("<I", 0x100000 + 12 + 4)
    code = text + pool + b"\x00\x00\x00\x00" + string[4:]
    table = tmp_path / "functions.csv"
    table.write_text("address,size,code,thumb,kind\n00100000,12,8,0,func\n0010000c,64,0,0,data\n")
    strings, slots, loads = S.analyse(code, S.Functions(str(table)))
    assert strings == [(0x100010, "Foo_Bar", "cpp", 42)]
    assert slots == {0x100010: [0x100008]}
    assert loads == [(0x100000, strings[0], 0x100000)]
    assert "LOC_Foo_Bar_cpp_42" in S.render_header(strings)
    assert S.render_attribution(loads).splitlines()[1] == "00100000,Foo_Bar.cpp,42,00100000"


def rows():
    with open(os.path.join(ROOT, "symbols", "source_locations.csv")) as f:
        return list(csv.DictReader(f))


def test_symbols_are_consistent():
    r = rows()
    assert [x["vaddr"] for x in r] == sorted(x["vaddr"] for x in r)
    assert len({x["name"] for x in r}) == len(r)
    for x in r:
        assert re.fullmatch(r"[0-9a-f]{8}", x["vaddr"])
        stem, ext = x["file"].rsplit(".", 1)
        assert x["name"] == S.symbol_name(stem, ext, x["line"])


def test_header_matches_symbols():
    with open(os.path.join(ROOT, "include", "source_locations.h")) as f:
        declared = re.findall(r"extern const char (\w+)\[\];", f.read())
    assert sorted(declared) == sorted(x["name"] for x in rows())


def test_no_paths_committed():
    for p in ("symbols/source_locations.csv", "config/us/source_attribution.csv", "include/source_locations.h"):
        with open(os.path.join(ROOT, p)) as f:
            assert "\\" not in f.read().replace('"<path>\\\\<file>(<line>)"', "")
