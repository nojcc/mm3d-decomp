"""The project's file list (tools/repo_files.py) and the checks that use it: check.py and no_game_bytes.py."""

import os
import random
import subprocess

import check
import no_game_bytes
import repo_files


def write(root, path, data=b"\n"):
    full = os.path.join(root, path)
    os.makedirs(os.path.dirname(full) or root, exist_ok=True)
    with open(full, "wb") as f:
        f.write(data)


def fake_game(root):
    """A made-up code.bin under orig/us (ignored, as in the project) and 40 bytes copied out of it."""
    rng = random.Random(1)
    code = bytes(rng.randrange(256) for _ in range(4096))
    write(root, "orig/us/code.bin", code)
    write(root, ".gitignore", b"*.o\norig/\n")
    return code[256:296]


def test_files_include_new_files_but_not_ignored_ones(tmp_path):
    root = str(tmp_path)
    subprocess.run(["git", "init", "-q", root], check=True)
    for p in ("src/added.cpp", "src/new/unadded.cpp", "src/built.o", "other/x.cpp"):
        write(root, p)
    write(root, ".gitignore", b"*.o\n")
    subprocess.run(["git", "add", ".gitignore", "src/added.cpp"], cwd=root, check=True)

    assert sorted(repo_files.files("src", root=root)) == ["src/added.cpp", "src/new/unadded.cpp"]
    assert sorted(check.tracked("src", root=root)) == ["src/added.cpp", "src/new/unadded.cpp"]


def test_game_bytes_are_found_in_a_file_not_yet_added(tmp_path):
    root = str(tmp_path)
    subprocess.run(["git", "init", "-q", root], check=True)
    copied = fake_game(root)
    write(root, "src/clean.cpp", b"int x;\n")
    subprocess.run(["git", "add", ".gitignore", "src/clean.cpp"], cwd=root, check=True)
    assert no_game_bytes.main(root) == 0

    write(root, "src/new.cpp", b"// " + copied + b"\n")  # never added
    assert no_game_bytes.main(root) == 1
