"""compile.py's choice of compiler: RVCT 4.1 for src/sdk/ and src/sound/, 5.04 b82 for the rest."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import compile as build  # noqa: E402


def test_sdk_files_use_rvct_41():
    assert build.armcc_for(build.ROOT / "src/sdk/a.cpp") == build.SDK_ARMCC
    assert build.armcc_for(build.ROOT / "src/sdk/fs/a.cpp") == build.SDK_ARMCC


def test_sound_files_use_rvct_41():
    assert build.armcc_for(build.ROOT / "src/sound/a.cpp") == build.SDK_ARMCC


def test_other_files_use_504():
    assert build.armcc_for(build.ROOT / "src/game/z_actor.cpp") == build.ARMCC
    assert build.armcc_for(build.ROOT / "src/game/sdk/a.cpp") == build.ARMCC
    assert build.armcc_for(build.ROOT / "src/game/sound/a.cpp") == build.ARMCC


def test_only_the_compiler_and_fpu_differ():
    game = build.compile_cmd(build.ROOT / "src/game/a.cpp", "a.o", "plain")
    sdk = build.compile_cmd(build.ROOT / "src/sdk/a.cpp", "a.o", "plain")
    assert game[1] == str(build.ARMCC) and sdk[1] == str(build.SDK_ARMCC)
    assert sdk[2:-3] == game[2 : 3 + len(build.CFLAGS)] + ["--fpu=softvfp"] + game[3 + len(build.CFLAGS) : -3]


def test_sound_files_keep_hardware_floats():
    game = build.compile_cmd(build.ROOT / "src/game/a.cpp", "a.o", "plain")
    sound = build.compile_cmd(build.ROOT / "src/sound/a.cpp", "a.o", "plain")
    assert sound[1] == str(build.SDK_ARMCC) and sound[2:-2] == game[2:-2][:-1] + [sound[-3]]
