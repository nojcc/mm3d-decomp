"""compile.py's incremental build: when an object counts as current (up_to_date), and reading armcc's --depend
output (read_depend). No compiler or game data."""

import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import compile as build  # noqa: E402


def make(tmp_path, cmd=("armcc", "-c")):
    src = tmp_path / "a.cpp"
    hdr = tmp_path / "a.h"
    obj = tmp_path / "a.o"
    src.write_text("int f(void) { return 1; }\n")
    hdr.write_text("// header\n")
    obj.write_bytes(b"object")
    deps = {str(p): build.file_hash(str(p)) for p in (src, hdr)}
    build.stamp_path(obj).write_text(json.dumps({"cmd": list(cmd), "deps": deps}))
    build._hashes.clear()
    return src, hdr, obj, list(cmd)


def test_current_when_nothing_changed(tmp_path):
    _, _, obj, cmd = make(tmp_path)
    assert build.up_to_date(obj, cmd)


def test_touch_without_change_is_still_current(tmp_path):
    src, _, obj, cmd = make(tmp_path)
    os.utime(src, None)
    assert build.up_to_date(obj, cmd)


def test_header_edit_rebuilds(tmp_path):
    _, hdr, obj, cmd = make(tmp_path)
    hdr.write_text("// header, edited\n")
    assert not build.up_to_date(obj, cmd)


def test_source_edit_rebuilds(tmp_path):
    src, _, obj, cmd = make(tmp_path)
    src.write_text("int f(void) { return 2; }\n")
    assert not build.up_to_date(obj, cmd)


def test_deleted_header_rebuilds(tmp_path):
    _, hdr, obj, cmd = make(tmp_path)
    hdr.unlink()
    assert not build.up_to_date(obj, cmd)


def test_other_command_rebuilds(tmp_path):
    _, _, obj, cmd = make(tmp_path)
    assert not build.up_to_date(obj, cmd + ["-DNON_MATCHING"])


def test_missing_object_or_stamp_rebuilds(tmp_path):
    _, _, obj, cmd = make(tmp_path)
    build.stamp_path(obj).unlink()
    assert not build.up_to_date(obj, cmd)
    _, _, obj, cmd = make(tmp_path)
    obj.unlink()
    assert not build.up_to_date(obj, cmd)


def test_read_depend(tmp_path):
    d = tmp_path / "a.d"
    d.write_text("build/a.o: /src/src/a.cpp\nbuild/a.o: /src/include/my\\ header.h\n")
    assert build.read_depend(d, "/src/src/a.cpp") == ["/src/src/a.cpp", "/src/include/my header.h"]


def test_read_depend_drops_wibos_drive(tmp_path):
    d = tmp_path / "a.d"
    d.write_text("build/a.o: Z:/src/tools_cache/armcc/bin/../include/string.h\n")
    assert build.read_depend(d, "/src/src/a.cpp") == ["/src/tools_cache/armcc/bin/../include/string.h"]


def test_each_object_is_parsed_once(monkeypatch):
    loads = []

    class FakeElf:
        sections = [dict(name="i.f", index=1), dict(name="i.g", index=2)]

        @classmethod
        def load(cls, path):
            loads.append(path)
            return cls()

        def relocations(self):
            return {2: [(4, 28, 7)]}

    monkeypatch.setattr(build, "Elf", FakeElf)
    placed = [(0x100, "a.o", "i.f", 8, "f"), (0x200, "b.o", "i.g", 8, "x"), (0x300, "a.o", "i.g", 8, "g")]
    got = sorted((addr, relocs) for _e, addr, relocs in build.placed_relocations(placed))
    assert got == [(0x100, []), (0x200, [(4, 28, 7)]), (0x300, [(4, 28, 7)])]
    assert sorted(loads) == ["a.o", "b.o"]
