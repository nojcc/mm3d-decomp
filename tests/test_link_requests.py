"""compile.py drops armcc's requests to armlink (R_ARM_NONE relocations) from an object, and nothing else."""

import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import compile as build  # noqa: E402

R_ARM_CALL = 28


def make_object(relocs):
    """A one-function object whose undefined symbols are 1 (_printf_d) and 2 (__2sprintf)."""
    strtab = b"\0_printf_d\0__2sprintf\0"
    symtab = bytes(16)
    for name in (b"_printf_d", b"__2sprintf"):
        symtab += struct.pack("<IIIBBH", strtab.index(name), 0, 0, 1 << 4, 0, 0)
    code = struct.pack("<2I", 0xEBFFFFFE, 0xE12FFF1E)
    rel = b"".join(struct.pack("<II", off, sym << 8 | typ) for off, typ, sym in relocs)
    names = b"\0i.f\0.rel\0.symtab\0.strtab\0"
    bodies = [
        (b"i.f", 1, code, 0, 0),
        (b".rel", 9, rel, 3, 1),
        (b".symtab", 2, symtab, 4, 1),
        (b".strtab", 3, strtab, 0, 0),
    ]
    out, headers = bytearray(52), [bytes(40)]
    for name, typ, body, link, info in bodies + [(b"", 3, names, 0, 0)]:
        headers.append(struct.pack("<10I", names.index(name), typ, 0, 0, len(out), len(body), link, info, 4, 0))
        out += body + bytes(-len(body) % 4)
    out[:4] = b"\x7fELF"
    struct.pack_into("<I", out, 0x20, len(out))
    struct.pack_into("<HHH", out, 0x2E, 40, len(headers), len(headers) - 1)
    return bytes(out) + b"".join(headers)


def test_requests_are_dropped():
    before = make_object([(0, 0, 1), (0, R_ARM_CALL, 2)])
    after = build.Elf(build.drop_link_requests(before))
    assert after.relocations() == {1: [(0, R_ARM_CALL, 2)]}
    assert after.data(1) == build.Elf(before).data(1)
    assert [s["bind"] for s in after.symbols()] == [0, build.STB_WEAK, 1]


def test_a_name_the_code_also_calls_stays_strong():
    after = build.Elf(build.drop_link_requests(make_object([(0, 0, 1), (0, R_ARM_CALL, 1)])))
    assert after.relocations() == {1: [(0, R_ARM_CALL, 1)]}
    assert [s["bind"] for s in after.symbols()] == [0, 1, 1]


def test_other_objects_are_unchanged():
    data = make_object([(0, R_ARM_CALL, 2)])
    assert build.drop_link_requests(data) == data
