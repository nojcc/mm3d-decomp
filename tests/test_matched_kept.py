"""matched_kept: a function matched before and no longer placed is named, with its file."""

import matched_kept


def _setup(tmp_path, monkeypatch, listed, ld_lines):
    lst = tmp_path / "matched.csv"
    lst.write_text("address,name,unit\n" + "".join("%s\n" % row for row in listed))
    ld = tmp_path / "code.ld"
    ld.write_text("".join("  %s\n" % line for line in ld_lines))
    monkeypatch.setattr(matched_kept, "LIST", str(lst))
    monkeypatch.setattr(matched_kept, "LD", str(ld))
    monkeypatch.setattr(matched_kept, "names", lambda: {0x2851CC: "EnAni_HangInTree"})
    return lst


PIECE_A = ".c_002851cc 0x002851cc : { obj/src/game/actors/En_Ani/z_en_ani_3.o(i.EnAni_HangInTree) }"
PIECE_B = ".c_00110e70 0x00110e70 : { obj/src/game/gamealloc_2.o(i.GameAlloc_Cleanup) }"
DATA = ".c_00621f70 0x00621f70 : { obj/src/game/z_bg.o(.constdata) }"


def test_lost_function_is_named(tmp_path, monkeypatch, capsys):
    _setup(tmp_path, monkeypatch, ["002851cc,EnAni_HangInTree,src/game/actors/En_Ani/z_en_ani_3"], [PIECE_B])
    monkeypatch.setattr("sys.argv", ["matched_kept.py"])
    assert matched_kept.main() == 1
    out = capsys.readouterr().out
    assert "EnAni_HangInTree" in out and "z_en_ani_3.cpp" in out


def test_allow_lost_and_write(tmp_path, monkeypatch):
    lst = _setup(
        tmp_path, monkeypatch, ["002851cc,EnAni_HangInTree,src/game/actors/En_Ani/z_en_ani_3"], [PIECE_B, DATA]
    )
    monkeypatch.setattr("sys.argv", ["matched_kept.py", "--write"])
    assert matched_kept.main() == 1
    assert "002851cc" in lst.read_text()  # not rewritten while something is lost
    monkeypatch.setattr("sys.argv", ["matched_kept.py", "--write", "--allow-lost", "0x2851cc"])
    assert matched_kept.main() == 0
    assert lst.read_text() == "address,name,unit\n00110e70,GameAlloc_Cleanup,src/game/gamealloc_2\n"


def test_kept_passes_and_names_come_from_the_table(tmp_path, monkeypatch):
    lst = _setup(tmp_path, monkeypatch, [], [PIECE_A, PIECE_B])
    monkeypatch.setattr("sys.argv", ["matched_kept.py", "--write"])
    assert matched_kept.main() == 0
    monkeypatch.setattr("sys.argv", ["matched_kept.py"])
    assert matched_kept.main() == 0
    assert "002851cc,EnAni_HangInTree,src/game/actors/En_Ani/z_en_ani_3" in lst.read_text()


def test_a_function_linked_from_a_copy_keeps_its_unit(tmp_path, monkeypatch):
    _setup(tmp_path, monkeypatch, [], [PIECE_A.replace("{ obj/", "{ link/")])
    assert matched_kept.placed() == {0x2851CC: ("EnAni_HangInTree", "src/game/actors/En_Ani/z_en_ani_3")}


def test_committed_list_matches_report():
    assert matched_kept.count_only() == 0
