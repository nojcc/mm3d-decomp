#!/usr/bin/env python3
"""Compile every C file with other optimisation flags and count the placed functions that stop matching.

    tools/docker-build.sh python3 tools/flag_probe.py
    tools/docker-build.sh python3 tools/flag_probe.py --armcc tools_cache/armcc/4.1/b1454/bin/armcc.exe

With --armcc, each compiler given compiles with the build's own flags instead (a file it fails to compile is
counted, and its functions are left out of the comparison).

The build's flags end in -O3 -Otime (docs/compiler.md). For each variant this recompiles src/ into a scratch
directory, with NON_MATCHING defined as the build compiles, and compares each placed C function with code.bin at its address, masking the words a relocation fills
in and the branches to the next instruction that compile.py turns into NOPs. The build's own flags must
come out with no differences, which checks the comparison itself.
"""

import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
from elf import STT_FUNC, Elf  # noqa: E402

import compile as build  # noqa: E402

VARIANTS = [["-O3", "-Otime"], ["-O2", "-Otime"], ["-O3", "-Ospace"], ["-O2", "-Ospace"]]
NOP, B_NEXT = 0xE320F000, 0xEAFFFFFF


def compile_variant(srcs, opt, outdir, armcc=None):
    """Objects of every source; a source the compiler rejects is left out (the count is returned too)."""

    def one(src):
        obj = outdir / (src.relative_to(ROOT).as_posix().replace("/", "__") + ".o")
        flags = [f for f in (build.CFLAGS if armcc else build.cflags_for(src)) if f not in ("-O3", "-Otime")] + opt
        # as the build: every file with NON_MATCHING defined, so its context C keeps the data layout
        cmd = ["wibo", str(armcc or build.armcc_for(src)), "-c", *flags, "-DNON_MATCHING"]
        for inc in build.INCLUDES:
            cmd += ["-I", str(ROOT / inc)]
        if armcc is None:
            build.run(cmd + [str(src), "-o", str(obj)], cwd=ROOT)
            return obj
        r = subprocess.run(cmd + [str(src), "-o", str(obj)], cwd=ROOT, capture_output=True)
        return obj if r.returncode == 0 and obj.exists() else None

    with ThreadPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) - 1)) as ex:
        objs = list(ex.map(one, srcs))
    return [o for o in objs if o], sum(o is None for o in objs)


def placed_addresses():
    ld = (ROOT / "build" / "us" / "code.ld").read_text()
    return {int(a, 16) for a in re.findall(r"\.c_([0-9a-f]{8}) 0x[0-9a-f]+ : \{ \S+\(i\.", ld)}


def compare(objs, names, functions, code):
    placed = placed_addresses()
    total, differ = 0, []
    for obj in objs:
        e = Elf.load(obj)
        syms = list(e.symbols())
        relocs = e.reloc_offsets()
        for s in e.sections:
            if not s["name"].startswith("i.") or s["size"] == 0:
                continue
            funcs = [
                y for y in syms if y["shndx"] == s["index"] and y["type"] == STT_FUNC and y["name"] != "__switch$$"
            ]
            # placed functions only: a NON_MATCHING context function is compiled but never placed
            if not funcs or funcs[0]["name"] not in names or names[funcs[0]["name"]] not in placed:
                continue
            name = funcs[0]["name"]
            addr = names[name]
            total += 1
            size = functions[addr][0]
            data = e.data(s["index"])
            if len(data) > size:
                differ.append((name, "%d bytes, the original %d" % (len(data), size)))
                continue
            masked = relocs.get(s["index"], set())
            bad = 0
            for off in range(0, len(data) - len(data) % 4, 4):
                if off in masked:
                    continue
                (mine,) = struct.unpack_from("<I", data, off)
                (orig,) = struct.unpack_from("<I", code, addr - build.BASE_ADDR + off)
                if mine != orig and not (mine == B_NEXT and orig == NOP):
                    bad += 1
            if bad:
                differ.append((name, "%d words" % bad))
    return total, differ


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--armcc", action="append", help="another armcc.exe to compile with, with the build's flags")
    args = ap.parse_args()
    code = build.ORIG.read_bytes()
    names = build.symbols.addresses()
    functions = build.load_functions()
    srcs = build.sources()
    if args.armcc:
        for armcc in args.armcc:
            with tempfile.TemporaryDirectory() as tmp:
                objs, failed = compile_variant(srcs, ["-O3", "-Otime"], Path(tmp), ROOT / armcc)
                total, differ = compare(objs, names, functions, code)
            print(
                "%-44s %d of %d C functions differ (%d of %d files did not compile)"
                % (armcc, len(differ), total, failed, len(srcs))
            )
            for name, why in differ[:5]:
                print("    %s: %s" % (name, why))
        return 0
    for opt in VARIANTS:
        with tempfile.TemporaryDirectory() as tmp:
            objs, _failed = compile_variant(srcs, opt, Path(tmp))
            total, differ = compare(objs, names, functions, code)
        print("%-16s %d of %d C functions differ" % (" ".join(opt), len(differ), total))
        for name, why in differ[:5]:
            print("    %s: %s" % (name, why))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
