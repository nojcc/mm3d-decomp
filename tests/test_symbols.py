"""symbols: symbols/functions.csv's mangled column, and the demangler the checks use."""

import progress_categories
import pytest

import symbols


@pytest.mark.parametrize(
    "sym,name",
    [
        ("_ZN14AnimPlayerList6UpdateEv", "AnimPlayerList::Update"),
        ("_ZNK3Foo3getEi", "Foo::get"),
        ("_ZN2ns5Outer5InnerC1Ev", "ns::Outer::Inner::Inner"),
        ("_ZN3FooD0Ev", "Foo::~Foo"),
        ("_Z8freefuncv", "freefunc"),
        ("_ZThn4_N3Foo3getEi", "Foo::get"),
        ("Math_Vec3f_Copy", None),
        ("_ZTV10AnimPlayer", None),
    ],
)
def test_demangle(sym, name):
    assert symbols.demangle(sym) == name


def test_symbol_is_the_mangled_name_when_there_is_one(tmp_path):
    p = tmp_path / "functions.csv"
    p.write_text("vaddr,name,mangled\n00100000,Plain,\n00100010,Cls_Method,_ZN3Cls6MethodEv\n")
    assert symbols.symbols_at(str(p)) == {0x100000: "Plain", 0x100010: "_ZN3Cls6MethodEv"}
    assert symbols.names_at(str(p)) == {0x100000: "Plain", 0x100010: "Cls_Method"}
    assert symbols.addresses(str(p)) == {"Plain": 0x100000, "Cls_Method": 0x100010, "_ZN3Cls6MethodEv": 0x100010}


def test_the_committed_mangled_names_demangle():
    for r in symbols.load():
        if r["mangled"]:
            assert symbols.demangle(r["mangled"]), r


@pytest.mark.parametrize(
    "name,sdk",
    [
        ("svcCreateThread", True),
        ("srvGetServiceHandle", True),
        ("APT_SendParameter", True),
        ("LightEvent_Signal", True),
        ("threadCreate", True),
        ("ndspChnWaveBufAdd", True),
        ("__sync_init", True),
        ("IRUSER_SendIrNop", True),
        ("nngxRunCmdlist", True),
        ("GyroscopeReader_Reset", True),
        ("OrthonormalizeDirection", True),
        ("FUN_00192c40", False),
        ("Actor_UpdateAll", False),
        ("Camera_Init", False),
    ],
)
def test_sdk_names_are_told_from_the_games(name, sdk):
    assert progress_categories.is_sdk_name(name) == sdk
