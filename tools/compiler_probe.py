#!/usr/bin/env python3
"""compiler_probe.py: find which armcc build (and flags) reproduces MM3D's code.

Compiles C/C++ sources with every armcc build in tools_cache/armcc (inside the
mm3d-build Docker image, under wibo), reads each object's functions, masks the
words that carry relocations, and looks for each function in code.bin. A function
"matches" a build when that build's bytes equal the game's at some function entry,
relocated words aside.

Only our own (or OoT3D's CC0) C is compiled; nothing leaves this machine.

Usage:
  python3 tools/compiler_probe.py [--flags "..."] [--builds 4.1/b894,...] \\
      [--include DIR ...] SOURCE [SOURCE ...]
"""

import argparse
import collections
import csv
import os
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elf import Elf  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x100000
# OoT3D's flags (zeldaret/oot3d CMakeLists.txt), less --multibyte-chars --locale=japanese,
# which wibo cannot set up and which only affect how string literals are read.
OOT3D_FLAGS = (
    "--apcs=//interwork --cpu=MPCore --fpmode=fast --vfe --no_rtti --no_rtti_data "
    "--cpp --arm --force_new_nothrow --signed_chars "
    "--data-reorder --split_sections --forceinline -O3 -Otime"
)


def builds():
    root = os.path.join(REPO, "tools_cache", "armcc")
    out = []
    for ver in sorted(os.listdir(root)):
        for b in sorted(os.listdir(os.path.join(root, ver)), key=lambda x: int(x[1:])):
            out.append("%s/%s" % (ver, b))
    return out


def functions(obj_path):
    """[(name, bytes, masked word indexes, thumb)] for each function in the object."""
    e = Elf.load(obj_path)
    rel = e.reloc_offsets()
    out = []
    for sym in e.symbols():
        if sym["type"] != 2 or sym["shndx"] in (0, 0xFFF1, 0xFFF2) or not sym["size"]:
            continue
        thumb = sym["value"] & 1
        start = sym["value"] & ~1
        sec = e.data(sym["shndx"])
        # a function's literal pool follows it in its section (split_sections), so take the
        # section's remainder when the symbol is the section's only function
        end = len(sec) if start == 0 else start + sym["size"]
        body = sec[start:end]
        masked = {(o - start) // 4 for o in rel.get(sym["shndx"], ()) if start <= o < end}
        out.append((sym["name"], body, masked, thumb))
    return out


def load_game():
    with open(os.path.join(REPO, "orig", "us", "code.bin"), "rb") as f:
        code = f.read()
    entries = []
    with open(os.path.join(REPO, "config", "us", "functions.csv")) as f:
        for row in csv.DictReader(f):
            if row["kind"] == "func":
                entries.append(int(row["address"], 16))
    return code, entries


def mask_branches(w):
    """BL/B immediates are relocated too when the target is external; mask any branch imm."""
    if ((w >> 25) & 7) == 5:
        return w & 0xFF000000
    return w


def match_at(code, addr, body, masked, thumb):
    o = addr - BASE
    if o < 0 or o + len(body) > len(code):
        return False
    if thumb:
        return code[o : o + len(body)] == body  # Thumb probes: compare whole (rare)
    n = len(body) // 4
    for i in range(n):
        a = struct.unpack_from("<I", body, i * 4)[0]
        b = struct.unpack_from("<I", code, o + i * 4)[0]
        if i in masked:
            if ((a >> 25) & 7) == 5:  # relocated branch: keep the opcode
                if mask_branches(a) != mask_branches(b):
                    return False
            continue
        if a != b:
            return False
    return True


def compile_all(sources, build_list, flags, includes, outdir):
    """Compile every source with every build in one container run (or here, in the image)."""
    os.makedirs(os.path.join(REPO, outdir), exist_ok=True)
    inc = " ".join("-I%s" % i for i in includes)
    script = []
    for b in build_list:
        tag = b.replace("/", "_")
        for src in sources:
            obj = "%s/%s__%s.o" % (outdir, tag, os.path.splitext(os.path.basename(src))[0])
            script.append(
                "wibo tools_cache/armcc/%s/bin/armcc.exe -c %s %s %s -o %s >%s.log 2>&1 || echo FAIL %s %s"
                % (b, flags, inc, src, obj, obj, b, src)
            )
    # one script file: the command line would be too long for many builds and sources
    script_path = os.path.join(REPO, outdir, "compile.sh")
    with open(script_path, "w") as f:
        f.write("\n".join(script) + "\n")
    if shutil.which("wibo"):  # already in the build image
        r = subprocess.run(["sh", script_path], cwd=REPO, capture_output=True, text=True)
        sys.stderr.write(r.stdout + r.stderr)
        return
    cmd = [
        "docker",
        "run",
        "--rm",
        "--platform",
        "linux/amd64",
        "-v",
        "%s:/src" % REPO,
        "-w",
        "/src",
        "mm3d-build",
        "sh",
        os.path.relpath(script_path, REPO),
    ]
    r = subprocess.run(cmd, capture_output=True, text=True)
    sys.stderr.write(r.stdout + r.stderr)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("sources", nargs="+")
    ap.add_argument("--flags", default=OOT3D_FLAGS)
    ap.add_argument("--builds", default=None, help="comma-separated, e.g. 4.0/b821,4.1/b894")
    ap.add_argument("--include", "-I", action="append", default=[])
    ap.add_argument("--out", default="build/probe")
    ap.add_argument("--no-compile", action="store_true")
    ap.add_argument("--min-size", type=int, default=12, help="ignore functions smaller than this")
    ap.add_argument(
        "--list", action="store_true", help="list every match: function, size, and every entry whose bytes it equals"
    )
    args = ap.parse_args()

    blist = args.builds.split(",") if args.builds else builds()
    if not args.no_compile:
        compile_all(args.sources, blist, args.flags, args.include, args.out)
    code, entries = load_game()

    # function name -> build -> game address (or None)
    found = collections.defaultdict(dict)
    sizes = {}
    every = {}
    for b in blist:
        tag = b.replace("/", "_")
        for src in args.sources:
            obj = os.path.join(REPO, args.out, "%s__%s.o" % (tag, os.path.splitext(os.path.basename(src))[0]))
            if not os.path.exists(obj):
                continue
            for name, body, masked, thumb in functions(obj):
                if len(body) < args.min_size or len(masked) * 4 >= len(body):
                    continue
                sizes.setdefault(name, set()).add(len(body))
                hits = [a for a in entries if match_at(code, a, body, masked, thumb)]
                found[name][b] = hits[0] if hits else None
                if hits:
                    every.setdefault(name, set()).update(hits)
    if args.list:
        print("matches (function, size, entries):")
        for n in sorted(every, key=lambda n: min(every[n])):
            print("  %-40s %5d  %s" % (n[:40], max(sizes[n]), " ".join("0x%06x" % a for a in sorted(every[n]))))
        print()
    # report: functions that matched with at least one build, and which builds
    rows = [(n, d) for n, d in found.items() if any(v is not None for v in d.values())]
    discriminating = [(n, d) for n, d in rows if not all(v is not None for v in d.values())]
    print("builds: %s" % ", ".join(blist))
    print("functions found in MM3D with some build: %d of %d compiled" % (len(rows), len(found)))
    score = collections.Counter()
    for _n, d in rows:
        for b in blist:
            if d.get(b) is not None:
                score[b] += 1
    print("\nmatches per build:")
    for b in blist:
        print("  %-10s %d" % (b, score[b]))
    print("\nfunctions that tell builds apart:")
    for n, d in sorted(discriminating):
        addr = next(v for v in d.values() if v is not None)
        print("  %-40s 0x%06x  %s" % (n[:40], addr, " ".join("+" if d.get(b) is not None else "." for b in blist)))


if __name__ == "__main__":
    main()
