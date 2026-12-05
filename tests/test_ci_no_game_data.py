"""ci_no_game_data.sh: game data and binaries fail, a degenerate range is void."""

import os
import subprocess

import pytest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GUARD = os.path.join(ROOT, "tools", "checks", "ci_no_game_data.sh")


def run(*args, env=None):
    e = dict(os.environ)
    e.update(env or {})
    return subprocess.run(["bash", GUARD, *args], cwd=ROOT, env=e, capture_output=True, text=True).returncode


@pytest.mark.parametrize(
    "path",
    [
        "orig/us/code.bin",
        "romfs/actors/zelda2_link.zar",
        "build/us/code.ld",
        "tools_cache/armcc/armcc.exe",
        "dump/exheader.bin",
        "x/game.cia",
    ],
)
def test_denied_paths_fail(path):
    assert run(path) == 1


def test_text_files_pass():
    assert run("README.md", "src/game/z_actor.cpp", "symbols/functions.csv") == 0


def test_binary_file_fails(tmp_path):
    p = tmp_path / "notes.txt"
    p.write_bytes(bytes(range(256)) * 4)
    assert run(str(p)) == 1


def test_degenerate_range_is_void():
    assert run(env={"DIFF_BASE": "HEAD"}) == 2


def test_unknown_base_is_void():
    assert run(env={"DIFF_BASE": "no-such-ref-anywhere"}) == 2
