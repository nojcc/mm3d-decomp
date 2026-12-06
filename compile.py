#!/usr/bin/env python3
"""compile.py: build entry point for the MM3D matching decompilation.

Pipeline (USA 1.1, `us`):

    1. each src/**/*.c / *.cpp  -> armcc 5.04 b82 (under wibo)  -> build/us/obj/*.o
    2. every byte of orig/us/code.bin that no C function replaces
                                -> build/us/base.s (.incbin)     -> build/us/base.o
    3. one output section per piece, pinned at its address       -> build/us/code.ld
    4. arm-none-eabi-ld + objcopy                                -> build/us/code.bin
       (then armlink's --branchnop, on by default: a branch to the next instruction is a NOP)
    5. md5 against config/checksum.md5

A C function goes back at the address of the function it decompiles: its name is
looked up in symbols/functions.csv (a C++ function by its mangled name, the file's
`mangled` column), or it is called FUN_<address>. Every other name
the C refers to (functions, and data as DAT_<address> or by its symbols/data.csv
name) becomes an absolute symbol in the linker script. Nothing from the game is
committed: the bytes that are not C come from your own code.bin at build time.

CLI:

    python3 compile.py               # build and check
    python3 compile.py --no-check    # build only
    python3 compile.py --objects     # compile the C and check its names (no code.bin needed)
    python3 compile.py --non-matching  # the same with NON_MATCHING defined
    python3 compile.py --setup       # build, then write the objdiff targets and objdiff.json
    python3 compile.py --clean

On a Mac (or anywhere without wibo), the script re-runs itself inside the
mm3d-build Docker image (tools/docker-build.sh).
"""

import argparse
import csv
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / "tools"))
import progress_categories  # noqa: E402
import targets  # noqa: E402
from elf import SHN_UNDEF, STT_FUNC, Elf  # noqa: E402

import symbols  # noqa: E402

VERSION = "us"
ORIG = ROOT / "orig" / VERSION / "code.bin"
BUILD = ROOT / "build" / VERSION
BASE_ADDR = 0x100000
ARMCC = ROOT / "tools_cache" / "armcc" / "5.04" / "b82" / "bin" / "armcc.exe"
# docs/compiler.md. --multibyte-chars --locale=japanese are left out: wibo cannot set
# up the locale, and they only change how string literals are read.
CFLAGS = (
    "--apcs=//interwork --cpu=MPCore --fpmode=fast --vfe --no_rtti --no_rtti_data "
    "--cpp --arm --force_new_nothrow --signed_chars --data-reorder --split_sections "
    "--forceinline -O3 -Otime"
).split()
INCLUDES = ["include", "src"]
AUTO_NAME = re.compile(r"^(FUN|DAT|LAB|PTR)_([0-9a-fA-F]{8})$")
# Sections of an armcc object that never reach the image.
DROP_SECTIONS = re.compile(
    r"^(\.ARM\.exidx|\.debug|\.comment|\.arm_vfe_header|\.ARM\.attributes|"
    r"\.symtab|\.strtab|\.shstrtab|\.rel|__ARM_grp)"
)


class BuildError(Exception):
    pass


def run(cmd, **kw):
    r = subprocess.run(cmd, capture_output=True, text=True, **kw)
    if r.returncode != 0:
        raise BuildError("%s\n%s%s" % (" ".join(map(str, cmd)), r.stdout, r.stderr))
    return r


# ---- inputs

FUNCTIONS_CSV = ROOT / "config" / VERSION / "functions.csv"


def load_functions():
    """address -> (size, thumb) for every piece of .text (config/us/functions.csv)."""
    out = {}
    with open(FUNCTIONS_CSV) as f:
        for r in csv.DictReader(f):
            out[int(r["address"], 16)] = (int(r["size"]), r["thumb"] == "1")
    return out


def load_names(path):
    """name -> address from a vaddr,name CSV (missing file: empty)."""
    out = {}
    if not path.exists():
        return out
    with open(path) as f:
        for r in csv.DictReader(f):
            out[r["name"]] = int(r["vaddr"], 16)
    return out


def data_symbols():
    """Globals: symbols/data.csv, and the source-location strings (tools/source_locations.py)."""
    out = load_names(ROOT / "symbols" / "source_locations.csv")
    out.update(load_names(ROOT / "symbols" / "data.csv"))
    return out


def sources():
    out = []
    for p in sorted((ROOT / "src").rglob("*")):
        if p.suffix in (".c", ".cpp") and p.is_file():
            out.append(p)
    return out


# ---- step 1: compile


# --non-matching: compile with NON_MATCHING defined, into its own objects, to check that the
# C kept under #ifdef NON_MATCHING still compiles. It is never placed (docs/STYLE.md).
NON_MATCHING = False


def object_path(src):
    return BUILD / ("obj_nonmatching" if NON_MATCHING else "obj") / src.relative_to(ROOT).with_suffix(".o")


def compile_one(src):
    obj = object_path(src)
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = ["wibo", str(ARMCC), "-c", *CFLAGS]
    if NON_MATCHING:
        cmd.append("-DNON_MATCHING")
    for inc in INCLUDES:
        cmd += ["-I", str(ROOT / inc)]
    cmd += [str(src), "-o", str(obj)]
    run(cmd, cwd=ROOT)
    return obj


def compile_all(srcs):
    with ThreadPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) - 1)) as ex:
        return list(ex.map(compile_one, srcs))


# ---- step 2-3: place the C, fill the rest from code.bin


def c_functions(obj_paths, functions, names):
    """[(address, obj, section name, size)] for every C function, checked."""
    placed = []
    undefined = set()
    for obj in obj_paths:
        e = Elf.load(obj)
        syms = list(e.symbols())
        rels = e.relocations()
        for s in e.sections:
            if not (s["flags"] & 2) or DROP_SECTIONS.match(s["name"]) or s["size"] == 0:
                continue  # not allocated, or never placed
            if not s["name"].startswith("i."):
                raise BuildError(
                    "%s: section %s (%d bytes): C data is not placed yet; declare it "
                    "extern and name it in symbols/data.csv" % (obj.relative_to(ROOT), s["name"], s["size"])
                )
            # armcc labels a switch's jump table inside its function: __switch$$, a local "function"
            funcs = [
                y for y in syms if y["shndx"] == s["index"] and y["type"] == STT_FUNC and y["name"] != "__switch$$"
            ]
            if len(funcs) != 1 or funcs[0]["value"] != 0:
                raise BuildError(
                    "%s: section %s must hold exactly one function at offset 0" % (obj.relative_to(ROOT), s["name"])
                )
            name = funcs[0]["name"]
            m = AUTO_NAME.match(name)
            addr = names.get(name, int(m.group(2), 16) if m else None)
            if addr is None:
                raise BuildError(
                    "%s: %s is not in symbols/functions.csv (its name, or its mangled name for C++; or call it FUN_<address>)"
                    % (obj.relative_to(ROOT), name)
                )
            if addr not in functions:
                raise BuildError(
                    "%s: %s at %08x is not a function entry in config/us/functions.csv"
                    % (obj.relative_to(ROOT), name, addr)
                )
            size, thumb = functions[addr]
            if s["size"] > size and not NON_MATCHING:
                raise BuildError(
                    "%s: %s is %d bytes; the original is %d" % (obj.relative_to(ROOT), name, s["size"], size)
                )
            placed.append((addr, obj, s["name"], s["size"], name))
            # what the placed code refers to; references from sections that never reach the
            # image (a C++ class's type info from the --vfe call records, say) need no address
            for _off, _type, k in rels.get(s["index"], []):
                y = syms[k]
                if y["shndx"] == SHN_UNDEF and y["name"] and not y["name"].startswith("Lib$$"):
                    undefined.add(y["name"])
    placed.sort()
    for a, b in zip(placed, placed[1:]):
        if a[0] == b[0]:
            raise BuildError("%s is defined twice (%s and %s)" % (a[4], a[1], b[1]))
    defined = {p[4] for p in placed}
    return placed, undefined - defined


def write_base_and_script(placed, undefined, functions, names, data_names, image_size):
    """base.s covers every byte not replaced by C; code.ld pins every piece."""
    pieces = []  # (address, kind, payload)
    cur = BASE_ADDR
    for addr, obj, sec, size, _name in placed:
        if addr > cur:
            pieces.append((cur, "base", addr - cur))
        pieces.append((addr, "c", (obj, sec)))
        cur = addr + size
    end = BASE_ADDR + image_size
    if cur < end:
        pieces.append((cur, "base", end - cur))

    orig = os.path.relpath(ORIG, BUILD)
    with open(BUILD / "base.s", "w") as f:
        f.write("@ Generated by compile.py: the bytes of code.bin that are not C.\n")
        for addr, kind, payload in pieces:
            if kind == "base":
                f.write(
                    '\t.section .b_%08x,"ax",%%progbits\n\t.incbin "%s", 0x%x, 0x%x\n'
                    % (addr, orig, addr - BASE_ADDR, payload)
                )

    lines = ["/* Generated by compile.py. */", "SECTIONS", "{"]
    for addr, kind, payload in pieces:
        if kind == "base":
            lines.append("  .b_%08x 0x%08x : { base.o(.b_%08x) }" % (addr, addr, addr))
        else:
            obj, sec = payload
            lines.append("  .c_%08x 0x%08x : { %s(%s) }" % (addr, addr, os.path.relpath(obj, BUILD), sec))
    lines.append("  /DISCARD/ : { *(.ARM.exidx*) *(.debug*) *(.comment) *(.arm_vfe_header) }")
    lines.append("}")
    # absolute addresses for everything the C refers to
    missing = []
    for name in sorted(undefined):
        m = AUTO_NAME.match(name)
        if name in names:
            addr = names[name]
            if functions.get(addr, (0, False))[1]:
                addr |= 1  # Thumb
        elif name in data_names:
            addr = data_names[name]
        elif m:
            addr = int(m.group(2), 16)
            if functions.get(addr, (0, False))[1]:
                addr |= 1
        else:
            missing.append(name)
            continue
        lines.append("%s = 0x%08x;" % (name, addr))
    if missing:
        raise BuildError(
            "no address for: %s (add them to symbols/functions.csv or symbols/data.csv)" % ", ".join(missing)
        )
    (BUILD / "code.ld").write_text("\n".join(lines) + "\n")
    return pieces


# ---- step 4-5: link and check


def link():
    run(["arm-none-eabi-as", "-mcpu=mpcore", "-mfpu=vfpv2", "-o", "base.o", "base.s"], cwd=BUILD)
    run(["arm-none-eabi-ld", "--no-warn-mismatch", "-T", "code.ld", "-o", "code.elf"], cwd=BUILD)
    run(["arm-none-eabi-objcopy", "-O", "binary", "code.elf", "code.bin"], cwd=BUILD)


R_ARM_JUMP24 = 29
B_TO_NEXT = 0xEAFFFFFF  # b <the next instruction>
NOP = 0xE1A00000  # mov r0, r0


def branch_nops(placed):
    """armlink's --branchnop, on by default, which arm-none-eabi-ld does not do: a relocated branch
    that lands on the next instruction becomes a NOP. A C function that tail-calls the function
    after it (one the game falls through into) needs it."""
    path = BUILD / "code.bin"
    built = bytearray(path.read_bytes())
    for addr, obj, sec, _size, _name in placed:
        e = Elf.load(obj)
        index = next(s["index"] for s in e.sections if s["name"] == sec)
        for off, typ, _k in e.relocations().get(index, []):
            o = addr - BASE_ADDR + off
            if typ == R_ARM_JUMP24 and struct.unpack_from("<I", built, o)[0] == B_TO_NEXT:
                struct.pack_into("<I", built, o, NOP)
    path.write_bytes(bytes(built))


def check(placed, functions):
    """Each placed C function fills its piece and its bytes are the original's; then the md5.

    The md5 alone would pass a C function shorter than its piece whose missing tail is
    supplied by base.o from the original."""
    built = (BUILD / "code.bin").read_bytes()
    orig = ORIG.read_bytes()
    bad = []
    for addr, _obj, _sec, size, name in placed:
        o = addr - BASE_ADDR
        if size != functions[addr][0]:
            bad.append("%s (%08x): %d bytes, its piece is %d" % (name, addr, size, functions[addr][0]))
        elif built[o : o + size] != orig[o : o + size]:
            bad.append("%s (%08x): bytes differ from the original" % (name, addr))
    if bad:
        for line in bad:
            print("  " + line, file=sys.stderr)
        raise BuildError("%d placed C function(s) do not match their pieces" % len(bad))
    want = (ROOT / "config" / "checksum.md5").read_text().split()[0]
    got = hashlib.md5(built).hexdigest()
    if got != want:
        # Name the C functions whose bytes differ, and where.
        for addr, obj, _sec, size, name in placed:
            o = addr - BASE_ADDR
            a, b = built[o : o + size], orig[o : o + size]
            if a != b:
                k = next(i for i in range(size) if a[i] != b[i]) & ~3
                print(
                    "  %s (%08x, %s): differs at +0x%x: %s, original %s"
                    % (name, addr, obj.relative_to(ROOT), k, a[k : k + 4][::-1].hex(), b[k : k + 4][::-1].hex()),
                    file=sys.stderr,
                )
        raise BuildError("build/us/code.bin: FAILED (md5 %s, expected %s)" % (got, want))
    print("build/us/code.bin: OK")


def setup(placed):
    """objdiff targets for every unit, and objdiff.json."""
    code = ORIG.read_bytes()
    t = targets.Targets(
        ROOT,
        VERSION,
        code,
        BASE_ADDR,
        targets.load_functions(FUNCTIONS_CSV),
        symbols.addresses(),
        data_symbols(),
        progress_categories.load(),
    )
    by_obj = {}
    for addr, obj, _sec, _size, _name in placed:
        by_obj.setdefault(obj, []).append(addr)
    c_units = []
    for src in sources():
        obj = object_path(src)
        unit = str(src.relative_to(ROOT).with_suffix(""))
        c_units.append((unit, src, obj, sorted(by_obj.get(obj, []))))

    def assemble(s_path, o_path):
        run(["arm-none-eabi-as", "-mcpu=mpcore", "-mfpu=vfpv2", "-o", o_path, s_path])

    units = t.write(c_units, str(BUILD), assemble)
    targets.dump(targets.objdiff_json(units), ROOT / "objdiff.json")
    print("objdiff.json: %d units" % len(units))


def in_container():
    return shutil.which("wibo") is not None and shutil.which("arm-none-eabi-ld") is not None


def main():
    ap = argparse.ArgumentParser(description="Build MM3D (USA 1.1) code.bin.")
    ap.add_argument("--no-check", action="store_true")
    ap.add_argument("--objects", action="store_true", help="compile the C and check its names; needs no code.bin")
    ap.add_argument("--clean", action="store_true")
    ap.add_argument("--setup", action="store_true", help="also write objdiff targets and objdiff.json")
    ap.add_argument(
        "--non-matching",
        action="store_true",
        help="compile with NON_MATCHING defined and check names only (implies --objects)",
    )
    args = ap.parse_args()
    if args.non_matching:
        global NON_MATCHING
        NON_MATCHING = True
        args.objects = True

    if args.clean:
        shutil.rmtree(BUILD, ignore_errors=True)
        return 0
    if not in_container():
        return subprocess.call([str(ROOT / "tools" / "docker-build.sh"), "python3", "compile.py", *sys.argv[1:]])
    if not ARMCC.exists():
        raise BuildError("no compiler; run tools/setup_toolchain.sh")
    if not ORIG.exists() and not args.objects:
        raise BuildError(
            "no %s; extract it from your dump: python3 tools/extract_code.py <dump> orig/us" % ORIG.relative_to(ROOT)
        )

    BUILD.mkdir(parents=True, exist_ok=True)
    srcs = sources()
    objs = compile_all(srcs)
    print("compiled %d source files" % len(srcs))
    functions = load_functions()
    names = symbols.addresses()
    data_names = data_symbols()
    placed, undefined = c_functions(objs, functions, names)
    if args.objects:
        # Committed files only (CI): every C function names a table entry and fits it (the
        # size is not checked under NON_MATCHING: such C need not fit yet).
        print(
            "checked %d C functions against config/%s/functions.csv%s"
            % (len(placed), VERSION, " (NON_MATCHING)" if NON_MATCHING else "")
        )
        return 0
    image_size = ORIG.stat().st_size
    write_base_and_script(placed, undefined, functions, names, data_names, image_size)
    link()
    branch_nops(placed)
    print("placed %d C functions (%d bytes)" % (len(placed), sum(p[3] for p in placed)))
    if not args.no_check:
        check(placed, functions)
    if args.setup:
        setup(placed)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        print("error: %s" % e, file=sys.stderr)
        sys.exit(1)
