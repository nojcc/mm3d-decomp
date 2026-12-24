"""tools/checks/duplicate_types.py: what it counts as a duplicate type, a mixed global and a byte offset, and an
allowlist that can only shrink."""

import duplicate_types as dt


def cases(tmp_path, **files):
    for name, text in files.items():
        (tmp_path / (name + ".cpp")).write_text(text)
    return dt.cases(dt.scan([name + ".cpp" for name in files], root=str(tmp_path)))


def test_a_type_defined_in_two_files_is_a_case(tmp_path):
    a = "typedef struct Foo {\n    /* 0x0 */ int x;\n} Foo;\nstruct Bar;\n"
    assert cases(tmp_path, a=a, b="struct Foo { int x; };\nstruct Bar { int y; };\n") == {("type", "Foo"): 2}


def test_unnamed_typedefs_and_comments(tmp_path):
    a = "typedef enum { A } Kind;\n// struct Kind { };\n"
    assert cases(tmp_path, a=a, b="typedef enum { A } Kind;\n") == {("type", "Kind"): 2}
    assert cases(tmp_path, a=a, b="/* typedef enum { A } Kind; */\n") == {}


def test_a_global_with_two_types_is_a_case(tmp_path):
    assert cases(tmp_path, a="extern char D_1;\n", b="extern u32 D_1;\n") == {("global", "D_1"): 2}
    assert cases(tmp_path, a="extern struct Foo* D_1;\n", b="extern Foo* D_1; // 0x1\n") == {}
    assert cases(tmp_path, a="extern uint8_t D_1[];\n", b="extern u8 D_1[4];\n") == {}


def test_fixed_byte_offsets_are_cases(tmp_path):
    a = "*(u32*)((char*)self + 0x1C) = 0;\n*(u8*)(&D_1 + 12) = 1;\nx = (u8*)self->unk_4 - 8;\n"
    assert cases(tmp_path, a=a) == {("offset", "a.cpp"): 3}
    assert cases(tmp_path, a="p = (u8*)base + size;\nx = (s16)(y + 4);\nself->unk_1C = 0;\n") == {}


def test_only_new_cases_fail_and_fixed_ones_are_named():
    allowed = {("type", "Foo"): (2, ""), ("offset", "a.cpp"): (3, "")}
    assert dt.compare({("type", "Foo"): 2, ("offset", "a.cpp"): 3}, allowed) == ({}, {})
    new, fixed = dt.compare({("type", "Foo"): 3, ("offset", "a.cpp"): 1, ("global", "D_1"): 2}, allowed)
    assert new == {("type", "Foo"): 3, ("global", "D_1"): 2}
    assert fixed == {("offset", "a.cpp"): 1}


def test_the_allowlist_cannot_grow():
    base = {("type", "Foo"): (2, ""), ("offset", "a.cpp"): (3, "")}
    assert dt.grown({("offset", "b.cpp"): (3, "")}, base) == []  # a moved file
    assert dt.grown({**base, ("type", "Bar"): (2, "")}, base) == [("type", "Bar")]
    assert dt.grown({("offset", "a.cpp"): (4, "")}, base) == [("offset", "4 in all, 3 before")]


def test_write_only_shrinks(tmp_path):
    path = tmp_path / "allow.csv"
    dt.write(path, {("offset", "a.cpp"): (3, "why"), ("type", "Foo"): (2, "")})
    text = path.read_text()
    assert text.splitlines() == ["kind,name,count,why", "type,Foo,2,", "offset,a.cpp,3,why"]
    assert dt.read(text) == {("offset", "a.cpp"): (3, "why"), ("type", "Foo"): (2, "")}
