#!/usr/bin/env python3
"""Explain how config/us/functions.csv changed between two commits, by cause, with counts that add up.

    python3 tools/table_diff.py OLD NEW

Reads the table at both commits (git show), the progress categories at NEW, and orig/us/code.bin (not
committed) to name each new entry's cause. A cause is one of:

  split after a returned literal pool, by the instruction that returned before the pool
      (bx lr / ldm or pop with pc / a tail branch out of the piece / another write of pc)
  split, other (an entry added that does not follow a pool)
  removed (an old entry that is not in the new table)

Then the change in game functions: added minus removed, less those in the runtime or sdk categories.
"""

import collections
import csv
import io
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import arm_scan  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x100000


def table(rev):
    s = subprocess.run(["git", "show", rev + ":config/us/functions.csv"], capture_output=True, text=True, cwd=ROOT)
    if s.returncode:
        sys.exit(s.stderr)
    return {int(r["address"], 16): r for r in csv.DictReader(io.StringIO(s.stdout)) if r["kind"] == "func"}


def categories(rev):
    s = subprocess.run(
        ["git", "show", rev + ":config/us/progress_categories.csv"], capture_output=True, text=True, cwd=ROOT
    )
    return {int(r["address"], 16): r["category"] for r in csv.DictReader(io.StringIO(s.stdout))}


def returned_by(w):
    if (w & 0x0FFFFFF0) == 0x012FFF10:
        return "bx lr" if (w & 0xF) == 14 else "bx rN"
    if (w & 0x0E000000) == 0x08000000 and (w & (1 << 20)) and (w & 0x8000):
        return "ldm/pop with pc"
    if (w >> 24) == 0xEA:
        return "tail branch"
    return "other write of pc"


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    old, new = table(sys.argv[1]), table(sys.argv[2])
    cats = categories(sys.argv[2])
    code = (ROOT / "orig/us/code.bin").read_bytes()
    word = lambda a: struct.unpack_from("<I", code, a - BASE)[0]  # noqa: E731
    added = sorted(set(new) - set(old))
    removed = sorted(set(old) - set(new))
    causes = collections.Counter()
    for a in added:
        # the old piece this entry was split from, and its literal pool (pool_words, as gen_functions.py)
        p = max(x for x in old if x < a)
        pool = arm_scan.pool_words(code, BASE, p, int(old[p]["size"]))
        k = (a - p) // 4
        if (k - 1) in pool:
            j = k - 1
            while j in pool:
                j -= 1
            causes["split after a returned literal pool, returned by " + returned_by(word(p + 4 * j))] += 1
        else:
            causes["split, other"] += 1
    print("func entries: %d at %s, %d at %s" % (len(old), sys.argv[1], len(new), sys.argv[2]))
    for k, v in sorted(causes.items(), key=lambda kv: -kv[1]):
        print("  +%d  %s" % (v, k))
    print("  -%d  removed" % len(removed))
    add_game = sum(1 for a in added if cats.get(a, "game") == "game")
    rem_game = sum(1 for a in removed if cats.get(a, "game") == "game")
    print("net: +%d (sum of causes %+d)" % (len(new) - len(old), sum(causes.values()) - len(removed)))
    print(
        "game category: +%d added, -%d removed, net %+d; runtime/sdk: +%d"
        % (add_game, rem_game, add_game - rem_game, len(added) - add_game)
    )
    resized = [a for a in set(old) & set(new) if (old[a]["size"], old[a]["code"]) != (new[a]["size"], new[a]["code"])]
    split_parents = {max(x for x in old if x < a) for a in added}
    print(
        "entries kept with a new size: %d (%d shortened by a split, %d with another size or code change)"
        % (len(resized), len(split_parents & set(resized)), len(set(resized) - split_parents))
    )


if __name__ == "__main__":
    main()
