"""check.py's file list: tracked files and new ones git does not ignore."""

import os
import subprocess

import check


def write(root, path, data=b"\n"):
    full = os.path.join(root, path)
    os.makedirs(os.path.dirname(full) or root, exist_ok=True)
    with open(full, "wb") as f:
        f.write(data)


def test_tracked_includes_new_files_but_not_ignored_ones(tmp_path):
    root = str(tmp_path)
    subprocess.run(["git", "init", "-q", root], check=True)
    for p in ("src/added.cpp", "src/new/unadded.cpp", "src/built.o", "other/x.cpp"):
        write(root, p)
    write(root, ".gitignore", b"*.o\n")
    subprocess.run(["git", "add", ".gitignore", "src/added.cpp"], cwd=root, check=True)

    assert sorted(check.tracked("src", root=root)) == ["src/added.cpp", "src/new/unadded.cpp"]
