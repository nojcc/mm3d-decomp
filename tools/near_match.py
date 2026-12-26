#!/usr/bin/env python3
"""near_match.py: find MM3D functions that compiled C nearly or exactly reproduces.

The method behind most of the project's matches (docs/oot3d_shared.md): compile C
from a related project, zeldaret/oot3d or zeldaret/mm, with MM3D's compiler, then
compare every compiled function with every MM3D function of similar size. The
comparison leaves out what a different struct layout or a different address changes,
so a function that is the same code over another layout still scores high:

  - a branch (B/BL) keeps only its condition and opcode, not its target (so a call
    the object leaves to the linker compares like the game's resolved one);
  - every other instruction loses its low 12 bits: the immediate, the load/store
    offset or the second operand's shift;

The score is difflib's ratio over those normalised words (1.0: same instructions in
the same order). A candidate is also marked "exact" when its bytes, code and literal pool,
equal the compiled function's, relocated words aside: that C already compiles to MM3D's
function.

The C is compiled with compile.py's flags by armcc 5.04 b82 in the mm3d-build image.
Only C goes in; the comparison runs locally against your own orig/us/code.bin.

Usage:
  python3 tools/near_match.py -I DIR ... SOURCE.c ...     compile, then compare
  python3 tools/near_match.py --objects OBJ.o ...         compare objects you built
Options:
  --min-size N      skip compiled functions under N bytes of code (default 16)
  --min-ratio R     report candidates scoring at least R (default 0.8)
  --top K           candidates per function (default 3)
  --unnamed         only candidates with no name in symbols/functions.csv yet
  --sdk             compile with the SDK's compiler and options (docs/sdk.md)
  --sound           compile with the sound library's: the same compiler, hardware floats
  --json            machine-readable output

Exit codes: 0 done, 1 a compile failed or no function was read, 77 no code.bin or
compiler.
"""

import argparse
import bisect
import csv
import difflib
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from elf import STT_FUNC, Elf  # noqa: E402

ROOT = os.path.dirname(HERE)
BASE = 0x100000


def norm(w):
    """An instruction word without what a struct layout or an address changes."""
    if ((w >> 25) & 7) == 5:  # B, BL
        return w & 0xFF000000
    return w & 0xFFFFF000


def plain_name(name):
    """A C++-mangled function name without its signature: _Z6Foo_Bar... -> Foo_Bar."""
    if name.startswith("_Z"):
        i = 2
        while i < len(name) and name[i].isdigit():
            i += 1
        if i > 2:
            return name[i : i + int(name[2:i])]
    return name


def compiled_functions(obj_path, min_size):
    """[(name, raw words, normalised words, masked indexes)] for each ARM function.

    raw runs on past the code to the end of the function's section, its literal pool, when
    the function has the section to itself (--split_sections); words is the code alone."""
    e = Elf.load(obj_path)
    relocs = e.reloc_offsets()
    funcs = [s for s in e.symbols() if s["type"] == STT_FUNC and s["shndx"] not in (0, 0xFFF1, 0xFFF2)]
    per_section = {}
    for s in funcs:
        per_section[s["shndx"]] = per_section.get(s["shndx"], 0) + 1
    out = []
    for s in funcs:
        if s["size"] < min_size or s["value"] & 1:  # too small, or Thumb
            continue
        data = e.data(s["shndx"])
        start = s["value"]
        n = s["size"] // 4
        words = [norm(w) for w in struct.unpack_from("<%dI" % n, data, start)]
        if per_section[s["shndx"]] == 1 and start == 0:
            n = len(data) // 4
        masked = {(o - start) // 4 for o in relocs.get(s["shndx"], ()) if start <= o < start + 4 * n}
        raw = list(struct.unpack_from("<%dI" % n, data, start))
        out.append((plain_name(s["name"]), raw, words, masked))
    return out


class Game:
    """MM3D's ARM functions, indexed by code size in words."""

    def __init__(self, code, rows, names):
        self.code = code
        self.names = names
        self.by_size = {}
        for addr, size in rows:
            self.by_size.setdefault(size // 4, []).append(addr)
        self.sizes = sorted(self.by_size)
        self._words = {}

    @classmethod
    def load(cls, root):
        with open(os.path.join(root, "orig", "us", "code.bin"), "rb") as f:
            code = f.read()
        rows = []
        with open(os.path.join(root, "config", "us", "functions.csv")) as f:
            for r in csv.DictReader(f):
                if r["kind"] == "func" and r["thumb"] == "0":
                    rows.append((int(r["address"], 16), int(r["code"])))
        names = {}
        with open(os.path.join(root, "symbols", "functions.csv")) as f:
            for r in csv.DictReader(f):
                names[int(r["vaddr"], 16)] = r["name"]
        return cls(code, rows, names)

    def raw(self, addr, n):
        return struct.unpack_from("<%dI" % n, self.code, addr - BASE)

    def words(self, addr, n):
        key = (addr, n)
        if key not in self._words:
            self._words[key] = [norm(w) for w in self.raw(addr, n)]
        return self._words[key]

    def candidates(self, n, low=0.75, high=1.3):
        i = bisect.bisect_left(self.sizes, int(n * low))
        while i < len(self.sizes) and self.sizes[i] <= n * high:
            m = self.sizes[i]
            for addr in self.by_size[m]:
                yield addr, m
            i += 1


def exact(game, addr, raw, masked):
    """The compiled words, code and pool, equal the game's at addr, relocated words aside
    (a relocated branch must still be a branch of the same kind)."""
    got = game.raw(addr, len(raw))
    for i, (a, b) in enumerate(zip(raw, got)):
        if i in masked:
            if ((a >> 25) & 7) == 5 and norm(a) != norm(b):
                return False
            continue
        if a != b:
            return False
    return True


def best(game, raw, words, masked, min_ratio=0.8, top=3, unnamed=False):
    """[(ratio, address, exact)] of the best candidates, highest first."""
    found = []
    for addr, m in game.candidates(len(words)):
        if unnamed and addr in game.names:
            continue
        g = game.words(addr, m)
        sm = difflib.SequenceMatcher(None, words, g, autojunk=False)
        if sm.real_quick_ratio() < min_ratio or sm.quick_ratio() < min_ratio:
            continue
        r = sm.ratio()
        if r >= min_ratio:
            found.append((r, addr, m == len(words) and exact(game, addr, raw, masked)))
    found.sort(key=lambda x: (-x[0], -x[2], x[1]))
    return found[:top]


def compile_sources(sources, includes, outdir, setting="game"):
    """Compile with compile.py's flags and compiler for the setting (game, sdk or sound), in the build image."""
    sys.path.insert(0, ROOT)
    import compiler_probe  # noqa: E402

    import compile as build  # noqa: E402

    armcc = build.ARMCC if setting == "game" else build.SDK_ARMCC
    if not armcc.exists():
        print("near_match: no compiler; run tools/setup_toolchain.sh")
        sys.exit(77)
    tag = "/".join(armcc.parts[-4:-2])  # 5.04/b82
    flags = build.CFLAGS + build.SDK_CFLAGS if setting == "sdk" else build.CFLAGS
    compiler_probe.compile_all(sources, [tag], " ".join(flags), [os.path.relpath(i, ROOT) for i in includes], outdir)
    objs = []
    for src in sources:
        stem = os.path.splitext(os.path.basename(src))[0]
        obj = os.path.join(ROOT, outdir, "%s__%s.o" % (tag.replace("/", "_"), stem))
        if not os.path.exists(obj):
            print("near_match: %s did not compile (see %s.log)" % (src, os.path.relpath(obj, ROOT)))
            sys.exit(1)
        objs.append(obj)
    return objs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("sources", nargs="*", help="C or C++ files to compile")
    ap.add_argument("-I", "--include", action="append", default=[])
    ap.add_argument("--objects", nargs="+", default=[], help="compare these objects instead of compiling")
    ap.add_argument("--out", default="build/near_match")
    ap.add_argument("--min-size", type=int, default=16)
    ap.add_argument("--min-ratio", type=float, default=0.8)
    ap.add_argument("--top", type=int, default=3)
    ap.add_argument("--unnamed", action="store_true")
    ap.add_argument(
        "--sdk",
        dest="setting",
        action="store_const",
        const="sdk",
        default="game",
        help="compile with the SDK's compiler and options",
    )
    ap.add_argument(
        "--sound", dest="setting", action="store_const", const="sound", help="compile with the sound library's setting"
    )
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()
    if not args.sources and not args.objects:
        ap.error("give sources to compile or --objects")
    if not os.path.exists(os.path.join(ROOT, "orig", "us", "code.bin")):
        print("near_match: no orig/us/code.bin; extract it with tools/extract_code.py")
        return 77

    objs = list(args.objects)
    if args.sources:
        objs += compile_sources(
            [os.path.relpath(os.path.abspath(s), ROOT) for s in args.sources], args.include, args.out, args.setting
        )
    game = Game.load(ROOT)
    results = []
    for obj in objs:
        for name, raw, words, masked in compiled_functions(obj, args.min_size):
            hits = best(game, raw, words, masked, args.min_ratio, args.top, args.unnamed)
            results.append(
                dict(
                    function=name,
                    size=4 * len(words),
                    object=os.path.basename(obj),
                    candidates=[
                        dict(address="%08x" % a, ratio=round(r, 3), exact=x, name=game.names.get(a)) for r, a, x in hits
                    ],
                )
            )
    if not results:
        print("near_match: no function of %d bytes or more in the objects" % args.min_size)
        return 1
    results.sort(key=lambda r: -(r["candidates"][0]["ratio"] if r["candidates"] else 0))
    if args.json:
        json.dump(results, sys.stdout, indent=1)
        print()
        return 0
    for r in results:
        if not r["candidates"]:
            continue
        cands = "  ".join(
            "%s %.2f%s%s"
            % (c["address"], c["ratio"], " exact" if c["exact"] else "", " (%s)" % c["name"] if c["name"] else "")
            for c in r["candidates"]
        )
        print("%-40s %5d  %s" % (r["function"][:40], r["size"], cands))
    shown = sum(1 for r in results if r["candidates"])
    print("%d of %d compiled functions have a candidate at %.2f or more" % (shown, len(results), args.min_ratio))
    return 0


if __name__ == "__main__":
    sys.exit(main())
