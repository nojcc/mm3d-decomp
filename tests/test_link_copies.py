"""compile.py renames an object's data sections of the same name for the link, and changes nothing else in it."""

import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import compile as build  # noqa: E402


def make_object():
    """An object with two .data sections."""
    names = b"\0.data\0"
    bodies = [(b".data", b"one!"), (b".data", b"two!two!"), (b"", names)]
    out, headers = bytearray(52), [bytes(40)]
    for name, body in bodies:
        headers.append(struct.pack("<10I", names.index(name), 1, 3, 0, len(out), len(body), 0, 0, 4, 0))
        out += body
    out[:4] = b"\x7fELF"
    struct.pack_into("<I", out, 0x20, len(out))
    struct.pack_into("<HHH", out, 0x2E, 40, len(headers), len(headers) - 1)
    return bytes(out) + b"".join(headers)


def test_the_two_sections_get_their_own_names():
    before = make_object()
    after = build.Elf(build.rename_sections(before, {1: ".data_00674b5c", 2: ".data_00674ca0"}))
    assert [s["name"] for s in after.sections[1:3]] == [".data_00674b5c", ".data_00674ca0"]
    assert [after.data(1), after.data(2)] == [b"one!", b"two!two!"]


def test_an_unnamed_section_keeps_its_name():
    after = build.Elf(build.rename_sections(make_object(), {2: ".data_00674ca0"}))
    assert [s["name"] for s in after.sections[1:3]] == [".data", ".data_00674ca0"]
