#!/usr/bin/env python3
"""no_game_bytes.py: prove no committed file contains bytes copied from code.bin.

Indexes every 32-byte window of orig/us/code.bin that starts at a multiple of 4 and
has at least 8 distinct byte values (so padding and zero runs do not count), then
slides a 32-byte window over every file in the project, at every byte offset: the files git
tracks and the new ones it does not ignore (tools/repo_files.py). Any copy of 35 or more
consecutive bytes from code.bin contains one of the indexed windows, so it cannot pass unnoticed. Needs the contributor's own code.bin, so it runs locally
(CI has no game data to compare with; tools/checks/ci_no_game_data.sh guards there).

A match made only of printable ASCII is a quoted string (an assert path, a RomFS
path, a file name): docs name these, and they are listed but do not fail the check.
Any other match fails it.

Exit codes: 0 clean, 1 a file holds game bytes, 77 no code.bin to compare with.

Usage: python3 tools/checks/no_game_bytes.py
"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import repo_files  # noqa: E402

ROOT = repo_files.ROOT
WINDOW = 32


def main(root=ROOT):
    path = os.path.join(root, "orig", "us", "code.bin")
    if not os.path.exists(path):
        print("no orig/us/code.bin; nothing to compare with", file=sys.stderr)
        return 77
    code = open(path, "rb").read()
    index = {}
    for off in range(0, len(code) - WINDOW + 1, 4):
        w = code[off : off + WINDOW]
        if len(set(w)) >= 8:
            index.setdefault(w, off)
    files = repo_files.files(root=root)
    hits = 0
    quoted = []
    total = 0
    for rel in files:
        full = os.path.join(root, rel)
        if not os.path.isfile(full):
            continue
        data = open(full, "rb").read()
        total += len(data)
        strings = set()
        for i in range(0, len(data) - WINDOW + 1):
            w = data[i : i + WINDOW]
            off = index.get(w)
            if off is None:
                continue
            if all(32 <= b < 127 for b in w):
                strings.add(0x100000 + off)
                continue
            hits += 1
            print("%s+0x%x: 32 bytes equal to code.bin at 0x%x (%r)" % (rel, i, 0x100000 + off, w[:24]))
            break
        if strings:
            quoted.append((rel, len(strings)))
    for rel, n in quoted:
        print("quoted strings only: %s (%d string windows)" % (rel, n))
    print(
        "checked %d files, tracked and new (%d bytes) against %d windows of code.bin: %s"
        % (
            len(files),
            total,
            len(index),
            "%d file(s) with game bytes" % hits if hits else "no game bytes (%d file(s) quote strings)" % len(quoted),
        )
    )
    return 1 if hits else 0


if __name__ == "__main__":
    sys.exit(main())
