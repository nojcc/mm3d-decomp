"""Every header in include/, its subfolders included, compiles on its own (with the host's C++ compiler, if it
has one)."""

import glob
import os
import shutil
import subprocess

import pytest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CXX = shutil.which("clang") or shutil.which("gcc")
HEADERS = sorted(glob.glob(os.path.join(ROOT, "include", "**", "*.h"), recursive=True))


@pytest.mark.skipif(CXX is None, reason="no clang or gcc")
@pytest.mark.parametrize("header", HEADERS, ids=lambda h: os.path.relpath(h, os.path.join(ROOT, "include")))
def test_header_stands_alone(header):
    r = subprocess.run(
        [CXX, "-fsyntax-only", "-x", "c++", "-ffreestanding", "-I", os.path.join(ROOT, "include"), header],
        capture_output=True,
        text=True,
    )
    assert r.returncode == 0, r.stderr


def test_z3d_includes_every_subsystem_header():
    with open(os.path.join(ROOT, "include", "z3D.h")) as f:
        text = f.read()
    for h in glob.glob(os.path.join(ROOT, "include", "*.h")):
        name = os.path.basename(h)
        if name.startswith("z3D") and name != "z3D.h" or name == "color.h":
            assert '#include "%s"' % name in text, name
