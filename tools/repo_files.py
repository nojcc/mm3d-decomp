#!/usr/bin/env python3
"""repo_files.py: the project's files, for the checks that read them (tools/check.py, tools/checks/no_game_bytes.py).

Every tracked file, and every new file git does not ignore, so a file is checked before it is added
(git ls-files --cached --others --exclude-standard).
"""

import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def files(*patterns, root=ROOT):
    """The files matching the git pathspecs (all of them when none are given), as paths relative to root."""
    r = subprocess.run(
        ["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard", "--", *patterns],
        cwd=root,
        capture_output=True,
        check=True,
    )
    names = [f.decode() for f in r.stdout.split(b"\0") if f]
    return [p for p in names if os.path.isfile(os.path.join(root, p))]
