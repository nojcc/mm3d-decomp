"""tools/checks/duplicate_types.py: what it counts as a duplicate type, macro or helper, a repeated global or
function and a byte offset, and an allowlist that can only shrink."""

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
    assert cases(tmp_path, a="extern struct Foo* D_1;\nextern Foo* D_1; // 0x1\n") == {}
    assert cases(tmp_path, a="extern uint8_t D_1[];\nextern u8 D_1[4];\n") == {}


def test_a_global_declared_in_two_files_is_a_case(tmp_path):
    assert cases(tmp_path, a="extern u32 D_1;\n", b="extern u32 D_1;\n") == {("global", "D_1"): 2}
    assert cases(tmp_path, a="extern u32 D_1;\n", b="u32 D_1 = 0;\n") == {}


def test_a_function_declared_in_two_files_is_a_case(tmp_path):
    a = 'extern "C" {\nvoid Foo(int x); // 0x1\nBar* Baz(void (*fn)(void),\n         int y);\n}\n'
    assert cases(tmp_path, a=a, b="void Foo(int x);\n") == {("function", "Foo"): 2}
    assert cases(tmp_path, a=a, b='extern "C" Bar* Baz(void (*fn)(void), int y);\n') == {("function", "Baz"): 2}
    assert cases(tmp_path, a=a, b="void Foo(int x);\n", c="void Foo(int x);\n") == {("function", "Foo"): 3}


def test_definitions_calls_and_members_are_not_declarations(tmp_path):
    a = "void Foo(int x);\n"
    assert cases(tmp_path, a=a, b="void Foo(int x) {\n    Foo(x);\n    int y(x);\n}\n") == {}
    assert cases(tmp_path, a=a, b="struct Bar {\n    void Foo(int x);\n};\n// void Foo(int x);\n") == {}
    assert (
        cases(tmp_path, a=a, b="static void Foo(int x);\ntypedef void Foo(int x);\n#define A void Foo(int x);\n") == {}
    )
    assert cases(tmp_path, a="extern void (*D_1[])(int);\n", b="extern void (*D_2)(int);\n") == {}


def test_a_macro_defined_in_two_files_is_a_case(tmp_path):
    a = "#ifndef A_H\n#define A_H\n#define LIMB_MAX 14\n#define SQ(x) ((x) * (x))\n#endif\n"
    assert cases(tmp_path, a=a, b="#define LIMB_MAX 27\n") == {("macro", "LIMB_MAX"): 2}
    assert cases(tmp_path, a=a, b="  # define SQ(y) (y * y)\n") == {("macro", "SQ"): 2}
    assert cases(tmp_path, a=a, b="#define A_H\n// #define LIMB_MAX 14\n") == {}
    assert cases(tmp_path, a="#define rScale regs[1]\n", b="#define rScale regs[2]\n") == {}


def test_a_macro_defined_twice_in_one_file_is_a_case(tmp_path):
    assert cases(tmp_path, a="#define LIMB_MAX 14\n#define TWO 2\n#define LIMB_MAX 14\n") == {("macro", "LIMB_MAX"): 2}


def test_a_helper_defined_in_two_files_is_a_case(tmp_path):
    a = 'extern "C" {\nstatic inline void Set(Foo* self,\n                       int x) {\n    self->x = x;\n}\n}\n'
    assert cases(tmp_path, a=a, b="static void Set(Foo* self) {\n}\n") == {("helper", "Set"): 2}
    assert cases(tmp_path, a=a, b="inline int Set() {\n}\n") == {("helper", "Set"): 2}
    assert cases(tmp_path, a=a, b="static void Set(Foo* self);\nvoid Set(Bar* self) {\n}\n") == {}
    assert cases(tmp_path, a=a, b="struct Bar {\n    static void Set() {\n    }\n};\n") == {}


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


def test_a_kind_the_earlier_check_did_not_count_may_be_listed():
    allowed = {("macro", "A"): (2, ""), ("type", "Foo"): (2, "")}
    assert dt.grown(allowed, {}, ["type", "offset"]) == [("type", "Foo")]
    assert dt.grown(allowed, {}) == [("macro", "A"), ("type", "Foo")]


def test_write_only_shrinks(tmp_path):
    path = tmp_path / "allow.csv"
    dt.write(path, {("offset", "a.cpp"): (3, "why"), ("type", "Foo"): (2, "")})
    text = path.read_text()
    assert text.splitlines() == ["kind,name,count,why", "type,Foo,2,", "offset,a.cpp,3,why"]
    assert dt.read(text) == {("offset", "a.cpp"): (3, "why"), ("type", "Foo"): (2, "")}
