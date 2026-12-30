"""text_coverage: the committed table, report and sources agree."""

import text_coverage


def test_committed_files_pass():
    assert text_coverage.main() == 0


def test_gap_and_overrun_are_caught():
    rows = [
        dict(address=0x100000, size=8, code=8, thumb=False, kind="func"),
        dict(address=0x10000C, size=4, code=4, thumb=False, kind="func"),
    ]
    problems = text_coverage.check_table(rows, 0x100000, 0x100014)
    assert any("next piece starts" in p for p in problems)
    assert any("ends at" in p for p in problems)


def test_unknown_kind_and_code_size_are_caught():
    rows = [dict(address=0x100000, size=8, code=12, thumb=False, kind="blob")]
    problems = text_coverage.check_table(rows, 0x100000, 0x100008)
    assert any("unknown kind" in p for p in problems)
    assert any("code 12" in p for p in problems)


def test_definition_versus_declaration(tmp_path):
    src = tmp_path / "a.cpp"
    src.write_text('void Decl(int a);\nextern "C" {\nvoid Def(Actor* actor, f32 (*fn)(int)) {\n}\n}\n')
    assert text_coverage.defines(str(src), "Def")
    assert not text_coverage.defines(str(src), "Decl")
    assert not text_coverage.defines(str(src), "Missing")


def test_constructor_with_an_initialiser_list(tmp_path):
    src = tmp_path / "a.cpp"
    src.write_text("Foo::Foo() : unk_00(0), ptr(&unk_00) {\n}\n\nBar::Bar();\n")
    assert text_coverage.defines(str(src), "_ZN3FooC1Ev")
    assert not text_coverage.defines(str(src), "_ZN3BarC1Ev")


def test_body_of_a_destructor():
    in_class = "    ~Foo() {\n        bar.Close();\n    }\n"
    assert text_coverage.has_body(in_class, "~Foo")
    assert not text_coverage.has_body("    ~Foo(); // 0x100000\n", "~Foo")
    assert not text_coverage.has_body(in_class, "Close")
    assert text_coverage.has_body("Foo::~Foo() {\n}\n", "Foo::~Foo")
    assert not text_coverage.has_body("void MyFoo() {\n}\n", "Foo")


def test_a_second_bases_copy_counts_as_its_functions(tmp_path):
    src = tmp_path / "a.cpp"
    src.write_text("void Foo::vfunc_10(s32 arg) {\n}\n\nvoid Foo::vfunc_14(s32 arg);\n")
    assert text_coverage.defines(str(src), "_ZThn4_N3Foo8vfunc_10Ei")
    assert not text_coverage.defines(str(src), "_ZThn4_N3Foo8vfunc_14Ei")


def test_allocation_operators(tmp_path):
    src = tmp_path / "a.cpp"
    src.write_text(
        "void* operator new(size_t size, const std::nothrow_t&) throw() {\n}\n\n"
        "void* operator new[](size_t size, const std::nothrow_t&) throw();\n"
    )
    assert text_coverage.defines(str(src), "_ZnwjRKSt9nothrow_t")
    assert not text_coverage.defines(str(src), "_ZnajRKSt9nothrow_t")
    assert not text_coverage.defines(str(src), "_ZdlPv")


def test_a_static_initialiser_belongs_to_its_file(tmp_path):
    src = tmp_path / "unk_a.cpp"
    src.write_text("static Foo sFoo;\n")
    assert text_coverage.defines(str(src), "__sti___9_unk_a_cpp_b44da2cb")
    assert text_coverage.defines(str(src), "__sti___9_unk_a_cpp")
    assert not text_coverage.defines(str(src), "__sti___9_unk_b_cpp")
