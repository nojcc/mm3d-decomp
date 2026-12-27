#!/usr/bin/env python3
"""compile.py: build entry point for the MM3D matching decompilation.

Pipeline (USA 1.1, `us`):

    1. each src/**/*.c / *.cpp  -> armcc 5.04 b82 (under wibo)  -> build/us/obj/*.o
       (src/sdk/ and src/sound/ with RVCT 4.1 b1049; the SDK and the sound library were built with 4.1: docs/sdk.md)
       with -DNON_MATCHING: C that does not match yet is compiled as context (docs/build_pipeline.md)
       and never placed; a file that has such C is also compiled without it, into build/us/obj_plain/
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
    python3 compile.py --context-deps  # list placed functions whose match needs the NON_MATCHING context
    python3 compile.py --setup       # build, then write the objdiff targets and objdiff.json
    python3 compile.py --clean     # remove build/us; the next build compiles every file

Builds are incremental: an object is recompiled only when its source or a header it includes has changed
(docs/build_pipeline.md, Compile).

On a Mac (or anywhere without wibo), the script re-runs itself inside the
mm3d-build Docker image (tools/docker-build.sh).
"""

import argparse
import collections
import csv
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / "tools"))
import progress_categories  # noqa: E402
import targets  # noqa: E402
from elf import SHN_UNDEF, SHT_REL, SHT_RELA, SHT_SYMTAB, STT_FUNC, Elf  # noqa: E402

import symbols  # noqa: E402

VERSION = "us"
ORIG = ROOT / "orig" / VERSION / "code.bin"
BUILD = ROOT / "build" / VERSION
BASE_ADDR = 0x100000
ARMCC = ROOT / "tools_cache" / "armcc" / "5.04" / "b82" / "bin" / "armcc.exe"
# Nintendo's SDK was built with RVCT 4.1 (docs/sdk.md, "The compiler"): its files are in src/sdk/ and use it, with
# the same flags and SDK_CFLAGS.
SDK_ARMCC = ROOT / "tools_cache" / "armcc" / "4.1" / "b1049" / "bin" / "armcc.exe"
SDK_SRC = ROOT / "src" / "sdk"
# The sound library's player and commands were built with 4.1 too, but with hardware floats, as the game's files are:
# its files are in src/sound/ and use SDK_ARMCC without SDK_CFLAGS (docs/sdk.md, "The sound library's setting").
SOUND_SRC = ROOT / "src" / "sound"
# docs/compiler.md. --multibyte-chars --locale=japanese are left out: wibo cannot set
# up the locale, and they only change how string literals are read.
CFLAGS = (
    "--apcs=//interwork --cpu=MPCore --fpmode=fast --vfe --no_rtti --no_rtti_data "
    "--cpp --arm --force_new_nothrow --signed_chars --data-reorder --split_sections "
    "--forceinline -O3 -Otime"
).split()
SDK_CFLAGS = ["--fpu=softvfp"]
INCLUDES = ["include", "src"]
AUTO_NAME = re.compile(r"^(FUN|DAT|LAB|PTR)_([0-9a-fA-F]{8})$")
# Sections of an armcc object that never reach the image.
DROP_SECTIONS = re.compile(
    r"^(\.ARM\.exidx|\.debug|\.comment|\.arm_vfe_header|\.ARM\.attributes|"
    r"\.symtab|\.strtab|\.shstrtab|\.rel|__ARM_grp)"
)


# Where each kind of C data goes (docs/versions.md): its section and the segment it must fall in.
DATA_SECTIONS = {
    ".constdata": (0x61D000, 0x64B000),  # .rodata
    ".conststring": (0x61D000, 0x64B000),
    ".data": (0x64B000, 0x6B1000),
    ".bss": (0x6B1000, 0x7CE934),
}
# A static of an inline function used in several files (a singleton getter, an identity matrix) gets COMDAT
# sections of its own, named after the static's mangled name: .data__ZZ<...> (its guard, and the object if it is
# small), .bss__ZZ<...> (the object). Every object that uses it has a copy; the link keeps one (docs/compiler.md,
# Function-local statics).
COMDAT_DATA = re.compile(r"^(\.data|\.bss|\.constdata)_(_Z.+)$")
# The C++ static-constructor table: one self-relative word per file with a dynamic initialiser, pointing to the
# file's __sti___ function, which __cpp_initialize__aeabi_ (0x1009E0) calls at start-up (docs/compiler.md).
INIT_ARRAY = (0x64AAE8, 0x64AD28)


def is_bss(sec):
    """A zeroed section: a file's .bss, or an inline function's static's .bss__ZZ<...> (COMDAT_DATA)."""
    return sec == ".bss" or sec.startswith(".bss__Z")


def load_removed():
    """Functions armlink removed as unused (its default --remove): C that compiles to a function the game has no
    copy of, because every call to it was inlined in its own file. symbols/removed.csv names them, with the
    evidence."""
    path = ROOT / "symbols" / "removed.csv"
    if not path.exists():
        return set()
    with open(path) as f:
        return {r["name"] for r in csv.DictReader(f)}


REMOVED = load_removed()


def load_vtable_zeros():
    """Virtual functions armlink removed with --vfe (no call through their vtable slot reaches them): the game's
    vtable has 0 in their slot. symbols/vtable_zeros.csv names them, with the vtable and the evidence. A placed
    vtable's relocation to one is resolved to 0; a reference from placed code stops the build. When the C defines
    one (a class's deleting destructor, D0, which armcc emits with every virtual destructor), its section is
    discarded, as armlink did."""
    path = ROOT / "symbols" / "vtable_zeros.csv"
    if not path.exists():
        return set()
    with open(path) as f:
        return {r["name"] for r in csv.DictReader(f)}


VTABLE_ZEROS = load_vtable_zeros()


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
    """Globals: symbols/data.csv rows with no unit, and the source-location strings (tools/source_locations.py)."""
    out = load_names(ROOT / "symbols" / "source_locations.csv")
    with open(ROOT / "symbols" / "data.csv") as f:
        for r in csv.DictReader(f):
            if not r.get("unit"):
                out[r["name"]] = int(r["vaddr"], 16)
    return out


def unit_data_symbols():
    """A file's own data (statics): (unit, name) -> [addresses, ascending], from symbols/data.csv rows with a
    unit (the source path without its suffix, src/game/z_kankyo). Function-local statics of the same name in one
    file are listed once each, in address order."""
    out = {}
    with open(ROOT / "symbols" / "data.csv") as f:
        for r in csv.DictReader(f):
            if r.get("unit"):
                out.setdefault((r["unit"], r["name"]), []).append(int(r["vaddr"], 16))
    return {k: sorted(v) for k, v in out.items()}


def sources():
    out = []
    for p in sorted((ROOT / "src").rglob("*")):
        if p.suffix in (".c", ".cpp") and p.is_file():
            out.append(p)
    return out


# ---- step 1: compile


# Every file is compiled with NON_MATCHING defined: C kept under #ifdef NON_MATCHING (docs/STYLE.md) is the
# file's context. It is compiled with the file, so its statics are in the file's data and its calls keep a helper
# out of line, as in Grezzo's file, but it is never placed: its bytes stay the original's. A file that has such C is
# also compiled without it ("plain"); the functions only the first object defines are the context functions, and
# --context-deps compares the two.
OBJ_DIRS = {"context": "obj", "plain": "obj_plain"}


def object_path(src, variant="context"):
    return BUILD / OBJ_DIRS[variant] / src.relative_to(ROOT).with_suffix(".o")


def has_context(src):
    return b"NON_MATCHING" in src.read_bytes()


def plain_path(src):
    return object_path(src, "plain") if has_context(src) else object_path(src)


def armcc_for(src):
    """The compiler a source file is built with: RVCT 4.1 for the SDK's (src/sdk/) and the sound library's (src/sound/),
    else 5.04 b82."""
    return SDK_ARMCC if SDK_SRC in src.parents or SOUND_SRC in src.parents else ARMCC


def cflags_for(src):
    """The compile options of a source file."""
    return CFLAGS + SDK_CFLAGS if SDK_SRC in src.parents else CFLAGS


def compile_cmd(src, obj, variant):
    cmd = ["wibo", str(armcc_for(src)), "-c", *cflags_for(src)]
    if variant == "context":
        cmd.append("-DNON_MATCHING")
    for inc in INCLUDES:
        cmd += ["-I", str(ROOT / inc)]
    return cmd + [str(src), "-o", str(obj)]


# Incremental builds. Each object has a stamp beside it (<object>.stamp, JSON): the command that built it and the
# SHA-1 of every file the compile read (the source and each header armcc's --depend lists). An object is rebuilt
# when its stamp is missing, the command differs, or any of those files is gone or has other contents. Contents,
# not times: git and Docker's file sharing move times without changing a byte.
_hashes = {}
_hash_lock = threading.Lock()


def file_hash(path):
    with _hash_lock:
        h = _hashes.get(path)
    if h is None:
        try:
            h = hashlib.sha1(Path(path).read_bytes()).hexdigest()
        except OSError:
            h = ""
        with _hash_lock:
            _hashes[path] = h
    return h


def stamp_path(obj):
    return obj.with_name(obj.name + ".stamp")


def up_to_date(obj, cmd):
    try:
        stamp = json.loads(stamp_path(obj).read_text())
    except (OSError, ValueError):
        return False
    if not obj.exists() or stamp.get("cmd") != cmd or not stamp.get("deps"):
        return False
    return all(h and file_hash(p) == h for p, h in stamp["deps"].items())


def read_depend(d_path, src):
    """The files a compile read, from armcc's --depend output (one `object: file` line each, unix_escaped). armcc names
    its own headers through wibo's drive (Z:/src/tools_cache/...): the drive is dropped, so that they can be read."""
    deps = []
    for line in d_path.read_text().splitlines():
        _, sep, path = line.partition(": ")
        if sep:
            deps.append(path.strip().replace("\\ ", " ").removeprefix("Z:"))
    return deps or [str(src)]


R_ARM_NONE = 0
STB_WEAK = 2


def drop_link_requests(data):
    """An object without armcc's requests to armlink. For a call to sprintf, armcc also names the parts of printf the
    format string needs (_printf_d for %d), with R_ARM_NONE relocations: they change no bytes, but objdiff cannot read
    them and ld has no address for the names. The names become weak, so that ld leaves them undefined."""
    e = Elf(data)
    out = bytearray(data)
    asked, used = set(), set()
    for s in e.sections:
        if s["type"] not in (SHT_REL, SHT_RELA):
            continue
        n = 8 if s["type"] == SHT_REL else 12
        entries = [data[o : o + n] for o in range(s["off"], s["off"] + s["size"], n)]
        kept = []
        for entry in entries:
            info = struct.unpack_from("<I", entry, 4)[0]
            if info & 0xFF == R_ARM_NONE:
                asked.add(info >> 8)
            else:
                used.add(info >> 8)
                kept.append(entry)
        if len(kept) != len(entries):
            body = b"".join(kept)
            out[s["off"] : s["off"] + len(body)] = body
            struct.pack_into("<I", out, e.section_header(s["index"]) + 20, len(body))  # sh_size
    symtab = next((s for s in e.sections if s["type"] == SHT_SYMTAB), None)
    for y in e.symbols():
        if y["index"] in asked - used and y["shndx"] == SHN_UNDEF:
            out[symtab["off"] + y["index"] * 16 + 12] = STB_WEAK << 4 | y["type"]  # st_info
    return bytes(out)


def compile_one(job):
    """Compile one source (job: (src, variant)); return True if it was compiled, False if its object was current."""
    src, variant = job
    obj = object_path(src, variant)
    cmd = compile_cmd(src, obj, variant)
    if up_to_date(obj, cmd):
        return False
    obj.parent.mkdir(parents=True, exist_ok=True)
    stamp_path(obj).unlink(missing_ok=True)
    src_hash = hashlib.sha1(
        src.read_bytes()
    ).hexdigest()  # before the compile: an edit made during it rebuilds next time
    d_path = obj.with_name(obj.name + ".d")
    run(cmd + ["--depend=%s" % d_path, "--depend_format=unix_escaped"], cwd=ROOT)
    obj.write_bytes(drop_link_requests(obj.read_bytes()))
    deps = {p: file_hash(p) for p in read_depend(d_path, src)}
    deps[str(src)] = src_hash
    d_path.unlink(missing_ok=True)
    stamp_path(obj).write_text(json.dumps({"cmd": cmd, "deps": deps}, indent=0))
    return True


def compile_all(srcs):
    """Compile every source, skipping objects that are current (up_to_date); returns the context objects and the
    number of compiles run."""
    jobs = [(s, "context") for s in srcs] + [(s, "plain") for s in srcs if has_context(s)]
    with ThreadPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) - 1)) as ex:
        compiled = sum(ex.map(compile_one, jobs))
    return [object_path(s) for s in srcs], compiled, len(jobs)


def defined_functions(obj):
    e = Elf.load(obj)
    return {
        y["name"]
        for y in e.symbols()
        if y["type"] == STT_FUNC and y["shndx"] != SHN_UNDEF and y["shndx"] < 0xFF00 and y["name"] != "__switch$$"
    }


def context_functions(srcs):
    """object -> the names of its context functions: defined with NON_MATCHING, absent without it. A file's static
    constructor is not one when the plain object has one too: armcc names it after the file's first function
    (__sti___<file>_<hash>), which can be a context function, so the two objects name the same constructor
    differently."""
    out = {}
    for s in srcs:
        if not has_context(s):
            continue
        plain = defined_functions(plain_path(s))
        ctx = defined_functions(object_path(s)) - plain
        if any(n.startswith("__sti___") for n in plain):
            ctx = {n for n in ctx if not n.startswith("__sti___")}
        out[object_path(s)] = ctx
    return out


# ---- step 2-3: place the C, fill the rest from code.bin


def unit_of(obj):
    """The unit an object belongs to: its source path without the suffix (src/game/z_kankyo)."""
    rel = obj.relative_to(BUILD / OBJ_DIRS["context"])
    return str(rel.with_suffix(""))


def data_section(obj, s, syms, unit_names):
    """(address, obj, section name, size, label) for one data section of a C object.

    armcc puts all the data a file references in one .data (initialised, and zeroed objects of 4 bytes or less),
    one .constdata and one .bss, reached as the section's base plus an offset; a global nothing in the file
    references gets a section of its own (docs/build_pipeline.md, Data units). The section goes where its objects are:
    each object symbol in it that symbols/data.csv names for this unit gives the section's address
    (its address less its offset), and they must all agree. Its bytes are then checked like a function's."""
    unit = unit_of(obj)
    objs = sorted((y for y in syms if y["shndx"] == s["index"] and y["type"] == 1), key=lambda y: y["value"])
    seen = {}
    bases = {}
    for y in objs:
        k = seen.get(y["name"], 0)
        seen[y["name"]] = k + 1
        addrs = unit_names.get((unit, y["name"]), [])
        if k < len(addrs):
            bases.setdefault(addrs[k] - y["value"], []).append(y["name"])
    if not objs:
        # A section with no object symbols, such as the .constdata a local array's initializer gets:
        # symbols/data.csv names it by the section's own name (.constdata) for this unit.
        for a in unit_names.get((unit, s["name"]), [])[:1]:
            bases[a] = [s["name"]]
    where = "%s: %s (%d bytes)" % (obj.relative_to(ROOT), s["name"], s["size"])
    if not bases:
        raise BuildError(
            "%s: none of its objects (%s) has an address; name them in symbols/data.csv with unit %s"
            % (where, ", ".join(y["name"] for y in objs) or "no symbols", unit)
        )
    if len(bases) > 1:
        raise BuildError(
            "%s: its objects' addresses disagree: %s"
            % (where, "; ".join("%s at section base %08x" % (", ".join(v), b) for b, v in sorted(bases.items())))
        )
    addr = next(iter(bases))
    lo, hi = DATA_SECTIONS[s["name"]]
    if not (lo <= addr and addr + s["size"] <= hi):
        raise BuildError("%s: at %08x-%08x, outside %08x-%08x" % (where, addr, addr + s["size"], lo, hi))
    return (addr, obj, s["name"], s["size"], "%s(%s)" % (unit, s["name"]))


def comdat_section(obj, s, syms, data_names):
    """(address, obj, section name, size, label) for a COMDAT data section of an inline function's static
    (COMDAT_DATA). Its objects (the guard _ZGVZ<...>, the static _ZZ<...>) are global: symbols/data.csv names them
    with no unit, since every file that uses the inline function has the same section. As in data_section, each
    named object gives the section's address and they must agree."""
    kind, group = COMDAT_DATA.match(s["name"]).groups()
    where = "%s: %s (%d bytes)" % (obj.relative_to(ROOT), s["name"], s["size"])
    bases = {}
    for y in syms:
        if y["shndx"] == s["index"] and y["type"] == 1 and y["name"] in data_names:
            bases.setdefault(data_names[y["name"]] - y["value"], []).append(y["name"])
    if len(bases) != 1:
        objs = ", ".join(y["name"] for y in syms if y["shndx"] == s["index"] and y["type"] == 1)
        raise BuildError(
            "%s: %s"
            % (where, "its objects' addresses disagree" if bases else "name %s in symbols/data.csv (no unit)" % objs)
        )
    addr = next(iter(bases))
    lo, hi = DATA_SECTIONS[kind]
    if not (lo <= addr and addr + s["size"] <= hi):
        raise BuildError("%s: at %08x-%08x, outside %08x-%08x" % (where, addr, addr + s["size"], lo, hi))
    return (addr, obj, s["name"], s["size"], "%s(%s)" % (group, kind))


def init_array_section(obj, s, syms, rels, names):
    """(address, obj, section name, size, label) for a file's .init_array: one word, relocated to the file's
    static-constructor function (__sti___<file>_<first function>). It goes at the word of the game's table
    (INIT_ARRAY) that points to that function's address; the link writes it self-relative (--target1-rel), as
    armlink did, and it is checked like .data."""
    where = "%s: %s" % (obj.relative_to(ROOT), s["name"])
    targets_ = [syms[k]["name"] for _o, _t, k in rels.get(s["index"], [])]
    if s["size"] != 4 or len(targets_) != 1:
        raise BuildError(
            "%s: expected one entry, found %d bytes and %d relocations" % (where, s["size"], len(targets_))
        )
    fn = names.get(targets_[0])
    if fn is None:
        raise BuildError("%s: its static constructor %s is not in symbols/functions.csv" % (where, targets_[0]))
    orig = ORIG.read_bytes() if ORIG.exists() else b""
    for a in range(INIT_ARRAY[0], INIT_ARRAY[1], 4) if orig else ():
        if (a + struct.unpack_from("<I", orig, a - BASE_ADDR)[0]) & 0xFFFFFFFF == fn:
            return (a, obj, s["name"], 4, "%s(.init_array)" % unit_of(obj))
    if not orig:  # --objects: no image to look the entry up in; the name was checked
        return None
    raise BuildError(
        "%s: no entry of the game's static-constructor table points to %s (%08x)" % (where, targets_[0], fn)
    )


def comdat_once(comdat, placed, data, ctx):
    """One copy of each COMDAT group. ld keeps the copy of the object it loads first and discards the others, and it
    loads objects in the order code.ld first names them: the placed pieces and initialised data in address order,
    then .bss, then the context functions (write_base_and_script). So the copy placed is the one from the object
    named first; every copy must agree on its address and size."""
    first = {}
    for rank, items in enumerate(
        (placed + [d for d in data if not is_bss(d[2])], [d for d in data if is_bss(d[2])], ctx)
    ):
        for p in items:
            first[p[1]] = min(first.get(p[1], (rank, p[0])), (rank, p[0]))
    groups = {}
    for c in comdat:
        groups.setdefault(COMDAT_DATA.match(c[2]).group(2), []).append(c)
    out = []
    for _group, copies in sorted(groups.items()):
        objs = {c[1] for c in copies}
        keep = min(objs, key=lambda o: (first.get(o, (3, 0)), str(o)))
        for c in copies:
            same = [d for d in copies if d[2] == c[2]]
            if len({(d[0], d[3]) for d in same}) != 1:
                raise BuildError(
                    "%s: its copies disagree: %s"
                    % (c[2], "; ".join("%s at %08x (%d bytes)" % (d[1].relative_to(ROOT), d[0], d[3]) for d in same))
                )
        out += [c for c in copies if c[1] == keep]
    return out


def armcc_common_once(placed):
    """armcc's own out-of-line helpers (__ARM_common_*, e.g. __ARM_common_memclr4_8 for memset(p, 0, 8)) are
    COMDAT groups: every unit that needs one emits it, and the linker keeps the copy of the input it reads first,
    discarding the rest. ld reads its inputs in the order code.ld first names them, which is address order, so the
    copy kept and placed is the one from the object with the lowest placed address."""
    first = {}
    for p in placed:
        first[p[1]] = min(first.get(p[1], p[0]), p[0])
    keep = {}
    for p in placed:
        if p[4].startswith("__ARM_common_"):
            k = keep.get(p[4])
            if k is None or first[p[1]] < first[k[1]]:
                keep[p[4]] = p
    return [p for p in placed if not p[4].startswith("__ARM_common_") or keep[p[4]] is p]


def c_functions(obj_paths, functions, names, unit_names=None, context=None, data_names=None):
    """[(address, obj, section name, size, name)] for every C function, checked, and the same for every C data
    section and every context function (compiled, named, never placed)."""
    placed = []
    ctx = []
    context = context or {}
    data_names = data_names or {}
    data = []
    comdat = []
    removed = set()
    unit_names = unit_names or {}
    undefined = set()
    zeroed = set()  # defined here, but --vfe removed them (symbols/vtable_zeros.csv)
    for obj in obj_paths:
        e = Elf.load(obj)
        syms = list(e.symbols())
        rels = e.relocations()
        for s in e.sections:
            if not (s["flags"] & 2) or DROP_SECTIONS.match(s["name"]) or s["size"] == 0:
                continue  # not allocated, or never placed
            if s["name"] in DATA_SECTIONS or COMDAT_DATA.match(s["name"]) or s["name"] == ".init_array":
                if s["name"] in DATA_SECTIONS:
                    data.append(data_section(obj, s, syms, unit_names))
                elif s["name"] == ".init_array":
                    entry = init_array_section(obj, s, syms, rels, names)
                    if entry:
                        data.append(entry)
                    continue  # its one reference is the file's own static constructor
                else:
                    comdat.append(comdat_section(obj, s, syms, data_names))
                for _off, _type, k in rels.get(s["index"], []):
                    y = syms[k]
                    if y["shndx"] == SHN_UNDEF and y["name"]:
                        undefined.add(y["name"])
                continue
            if not s["name"].startswith("i."):
                raise BuildError(
                    "%s: section %s (%d bytes) is neither a function (i.*) nor data (%s)"
                    % (obj.relative_to(ROOT), s["name"], s["size"], ", ".join(DATA_SECTIONS))
                )
            # armcc labels a switch's jump table inside its function: __switch$$, a local "function"
            funcs = [
                y for y in syms if y["shndx"] == s["index"] and y["type"] == STT_FUNC and y["name"] != "__switch$$"
            ]
            if len(funcs) > 1:
                # a C++ destructor's base-object name (D2) is a zero-size alias at the complete destructor's (D1)
                # offset 0; the section is the one function, placed under its sized name
                funcs = [y for y in funcs if y["size"] or y["value"] != 0] or funcs
            if len(funcs) != 1 or funcs[0]["value"] != 0:
                raise BuildError(
                    "%s: section %s must hold exactly one function at offset 0" % (obj.relative_to(ROOT), s["name"])
                )
            name = funcs[0]["name"]
            if name in VTABLE_ZEROS:
                zeroed.add(name)
                continue  # removed by --vfe: discarded, and its vtable slot resolves to 0 (write_base_and_script)
            if name in REMOVED:
                removed.add(name)
                continue  # armlink's unused-section removal: the game has no copy (symbols/removed.csv)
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
            if name in context.get(obj, ()):
                # NON_MATCHING context: linked NOLOAD at its address, so calls to it resolve, and never placed
                ctx.append((addr, obj, s["name"], s["size"], name))
                for _off, _type, k in rels.get(s["index"], []):
                    y = syms[k]
                    if y["shndx"] == SHN_UNDEF and y["name"] and not y["name"].startswith("Lib$$"):
                        undefined.add(y["name"])
                continue
            size, thumb = functions[addr]
            if s["size"] > size:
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
                    if y["name"] in VTABLE_ZEROS:
                        raise BuildError(
                            "%s: %s calls %s, which symbols/vtable_zeros.csv says --vfe removed"
                            % (obj.relative_to(ROOT), name, y["name"])
                        )
    placed = armcc_common_once(placed)
    placed.sort()
    for a, b in zip(placed, placed[1:]):
        if a[0] == b[0]:
            raise BuildError("%s is defined twice (%s and %s)" % (a[4], a[1], b[1]))
    defined = {p[4] for p in placed + ctx}
    # a removed function no C here defines (the runtime library's __cxa_guard_release) is called all the same
    removed |= undefined & REMOVED
    data += comdat_once(comdat, placed, data, ctx)
    data.sort()
    pieces = sorted(placed + [d for d in data if not is_bss(d[2])])
    for a, b in zip(pieces, pieces[1:]):
        if a[0] + a[3] > b[0]:
            raise BuildError("%s (%08x-%08x) overlaps %s (%08x)" % (a[4], a[0], a[0] + a[3], b[4], b[0]))
    bss = [d for d in data if is_bss(d[2])]
    for a, b in zip(bss, bss[1:]):
        if a[0] + a[3] > b[0]:
            raise BuildError("%s (%08x-%08x) overlaps %s (%08x)" % (a[4], a[0], a[0] + a[3], b[4], b[0]))
    return placed, data, (undefined - defined - removed) | zeroed, undefined & removed, ctx


def rename_sections(data, new_names):
    """The object with some sections renamed ({section index: name}). The section names' string table moves to the
    end of the file with the new names after the old ones."""
    e = Elf(data)
    out = bytearray(data)
    (shstrndx,) = struct.unpack_from("<H", data, 0x32)
    names = bytearray(e.data(shstrndx))
    for index, name in new_names.items():
        struct.pack_into("<I", out, e.section_header(index), len(names))  # sh_name
        names += name.encode("latin-1") + b"\0"
    struct.pack_into("<II", out, e.section_header(shstrndx) + 16, len(out), len(names))  # sh_offset, sh_size
    return bytes(out + names)


def link_copies(data, unit_names):
    """Objects with two or more data sections of one name, which armcc gives an array that only another static's
    initialiser points to (sJntSphElementsInit). A linker script can't tell them apart: the first line that names the
    object's .data would take them all. Each such object is linked from a copy in link/, where each of these sections
    is named after its address. Returns {object: copy} and {(object, address): section name}."""
    count = collections.Counter((obj, sec) for _addr, obj, sec, _size, _label in data)
    copies, renamed = {}, {}
    for obj in sorted({o for (o, sec), n in count.items() if n > 1 and sec in DATA_SECTIONS}):
        e = Elf.load(obj)
        syms = list(e.symbols())
        new_names = {}
        for s in e.sections:
            if s["size"] and s["flags"] & 2 and count[(obj, s["name"])] > 1 and s["name"] in DATA_SECTIONS:
                addr = data_section(obj, s, syms, unit_names)[0]
                new_names[s["index"]] = renamed[(obj, addr)] = "%s_%08x" % (s["name"], addr)
        copy = BUILD / "link" / obj.relative_to(BUILD / OBJ_DIRS["context"])
        copy.parent.mkdir(parents=True, exist_ok=True)
        copy.write_bytes(rename_sections(obj.read_bytes(), new_names))
        copies[obj] = copy
    return copies, renamed


def write_base_and_script(
    placed, data, undefined, functions, names, data_names, image_size, inlined_only=(), context=(), link_names=({}, {})
):
    """base.s covers every byte not replaced by C; code.ld pins every piece. C .bss goes past the image, where
    objcopy writes nothing. link_names is link_copies' result."""
    copies, renamed = link_names

    def source(obj, sec, addr):
        return "%s(%s)" % (os.path.relpath(copies.get(obj, obj), BUILD), renamed.get((obj, addr), sec))

    pieces = []  # (address, kind, payload)
    cur = BASE_ADDR
    for addr, obj, sec, size, _name in sorted(placed + [d for d in data if not is_bss(d[2])]):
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
            lines.append("  .c_%08x 0x%08x : { %s }" % (addr, addr, source(obj, sec, addr)))
    for addr, obj, sec, _size, _name in data:
        if is_bss(sec):
            lines.append("  .z_%08x 0x%08x (NOLOAD) : { %s }" % (addr, addr, source(obj, sec, addr)))
    for addr, obj, sec, _size, _name in context:
        # NON_MATCHING context: at its address for the references to it, but never written to the image
        lines.append("  .x_%08x 0x%08x (NOLOAD) : { %s }" % (addr, addr, source(obj, sec, addr)))
    removed = "".join(" *(i.%s)" % n for n in sorted(REMOVED | VTABLE_ZEROS))
    lines.append("  /DISCARD/ : { *(.ARM.exidx*) *(.debug*) *(.comment) *(.arm_vfe_*)%s }" % removed)
    lines.append("}")
    # absolute addresses for everything the C refers to
    missing = []
    thumb = []
    for name in sorted(undefined):
        m = AUTO_NAME.match(name)
        if name in VTABLE_ZEROS:
            # only a placed vtable refers to it (c_functions stops on a call): its slot is 0, as armlink wrote it
            lines.append("%s = 0x00000000; /* removed by --vfe */" % name)
            continue
        if name in names:
            addr = names[name]
        elif name in data_names:
            lines.append("%s = 0x%08x;" % (name, data_names[name]))
            continue
        elif m:
            addr = int(m.group(2), 16)
        else:
            missing.append(name)
            continue
        if functions.get(addr, (0, False))[1]:
            thumb.append((name, addr))
        else:
            lines.append("%s = 0x%08x;" % (name, addr))
    # A Thumb function is defined in base.s as a Thumb function symbol, so that with --use-blx the link turns the
    # C's ARM `bl` into the game's `blx` (a linker-script assignment has no type: ld would leave the `bl`).
    with open(BUILD / "base.s", "a") as f:
        for name, addr in thumb:
            f.write("\t.global %s\n\t.thumb_set %s, 0x%08x\n" % (name, name, addr))
    for name in sorted(inlined_only):
        # a one-instruction function the game has no copy of: every call to it is replaced by its instruction
        # after the link (linker_inline), so the call needs only some address in range
        lines.append("%s = 0x%08x; /* inlined by the linker */" % (name, BASE_ADDR))
    if missing:
        raise BuildError(
            "no address for: %s (add them to symbols/functions.csv or symbols/data.csv)" % ", ".join(missing)
        )
    (BUILD / "code.ld").write_text("\n".join(lines) + "\n")
    return pieces


# ---- step 4-5: link and check


def link():
    run(["arm-none-eabi-as", "-mcpu=mpcore", "-mfpu=vfpv2", "-o", "base.o", "base.s"], cwd=BUILD)
    # --no-check-sections: a NON_MATCHING context function is linked NOLOAD at its address, over the base piece that
    # keeps the original bytes there. c_functions checks that no placed piece overlaps another.
    run(
        [
            "arm-none-eabi-ld",
            "--no-warn-mismatch",
            "--no-check-sections",
            "--use-blx",
            "--target1-rel",  # a .init_array entry is self-relative, as armlink writes R_ARM_TARGET1
            "-T",
            "code.ld",
            "-o",
            "code.elf",
        ],
        cwd=BUILD,
    )
    run(["arm-none-eabi-objcopy", "-O", "binary", "code.elf", "code.bin"], cwd=BUILD)


R_ARM_JUMP24 = 29
B_TO_NEXT = 0xEAFFFFFF  # b <the next instruction>
NOP = 0xE1A00000  # mov r0, r0


def placed_relocations(placed):
    """(object, address, relocations) for each placed piece, object by object, so that each object is parsed once: a
    file of 700 one-line functions is 700 pieces."""
    by_obj = {}
    for addr, obj, sec, _size, _name in placed:
        by_obj.setdefault(obj, []).append((addr, sec))
    for obj, pieces in by_obj.items():
        e = Elf.load(obj)
        relocs = e.relocations()
        index = {}
        for s in e.sections:
            index.setdefault(s["name"], s["index"])
        for addr, sec in pieces:
            yield e, addr, relocs.get(index[sec], [])


def branch_nops(placed):
    """armlink's --branchnop, on by default, which arm-none-eabi-ld does not do: a relocated branch
    that lands on the next instruction becomes a NOP. A C function that tail-calls the function
    after it (one the game falls through into) needs it."""
    path = BUILD / "code.bin"
    built = bytearray(path.read_bytes())
    for _e, addr, relocs in placed_relocations(placed):
        for off, typ, _k in relocs:
            o = addr - BASE_ADDR + off
            if typ == R_ARM_JUMP24 and struct.unpack_from("<I", built, o)[0] == B_TO_NEXT:
                struct.pack_into("<I", built, o, NOP)
    path.write_bytes(bytes(built))


R_ARM_PC24, R_ARM_CALL = 1, 28
BX_LR = 0xE12FFF1E
# One-instruction routines of ARM's runtime library that armcc calls and no C here defines, with the instruction
# armlink's --inline put in place of each call. armcc calls __cxa_guard_release after a function-local static's
# dynamic initialisation; in the game's single-threaded library it is `bx lr` (__cxa_guard_acquire, 0x303484, sets
# the guard word itself), so each guarded initialisation ends in `ldr r0, =<guard>` then a NOP
# (docs/compiler.md, Function-local statics). symbols/removed.csv lists it: the game has no copy.
LIBRARY_LEAVES = {"__cxa_guard_release": NOP}


def leaf_instruction(body):
    """The instruction armlink's --inline puts in place of a call to a function whose code is body, or None if it
    does not inline it. Only one-instruction functions: `bx lr` alone (the call becomes a NOP) or one unconditional
    instruction that does not touch pc, sp or lr, then `bx lr` (the call becomes that instruction). An ldm or stm
    counts when it does not write its base back: the message window's string constructor is one stm."""
    words = [struct.unpack_from("<I", body, k)[0] for k in range(0, len(body) - len(body) % 4, 4)]
    if words == [BX_LR]:
        return NOP
    if len(words) == 2 and words[1] == BX_LR:
        w = words[0]
        if (w >> 28) != 0xE or (w & 0x0E000000) == 0x0A000000:  # conditional, or a branch
            return None
        if (w & 0x0E000000) == 0x08000000:  # ldm/stm: bits 0-15 are the register list, bits 21 and 22 are W and S
            return None if (w & 0x0060E000) or ((w >> 16) & 0xF) in (13, 14, 15) else w
        regs = {(w >> 16) & 0xF, (w >> 12) & 0xF}
        # The low four bits are a register unless they are part of an immediate: a word or byte transfer's offset
        # (bit 25 clear), a data processing immediate (bit 25 set), or a halfword or signed one's offset (bit 22).
        kind = (w >> 25) & 7
        halfword = kind == 0 and (w & 0x90) == 0x90 and (w & 0x60) != 0
        if kind == 3 or (kind == 0 and not (halfword and w & 0x00400000)) or kind > 3:
            regs.add(w & 0xF)
        if regs & {13, 14, 15}:
            return None
        return w
    return None


def leaf_bodies(objs, functions, names, exclude=frozenset()):
    """name -> instruction for every function armlink would inline: C functions (placed or not) whose compiled
    code is one instruction, functions of the original image named in symbols/functions.csv whose code is, and the
    runtime library's (LIBRARY_LEAVES)."""
    out = dict(LIBRARY_LEAVES)
    orig = ORIG.read_bytes()
    for name, addr in names.items():
        if addr in functions and not functions[addr][1] and functions[addr][0] <= 8:
            body = orig[addr - BASE_ADDR : addr - BASE_ADDR + functions[addr][0]]
        elif addr not in functions and BASE_ADDR <= addr < BASE_ADDR + len(orig):
            # A named function that starts inside a table piece: the piece before it ends in a branch to it that
            # --branchnop made a NOP, so the two read as one (Collider_DestroyCylinder, after 0x2969B4).
            body = orig[addr - BASE_ADDR : addr - BASE_ADDR + 8]
        else:
            continue
        ins = leaf_instruction(body)
        if ins is not None:
            out[name] = ins
    for obj in objs:
        e = Elf.load(obj)
        for y in e.symbols():
            if (
                y["type"] == STT_FUNC
                and y["shndx"] not in (SHN_UNDEF,)
                and y["shndx"] < len(e.sections)
                and y["name"] not in exclude
            ):
                sec = e.sections[y["shndx"]]
                if sec["name"] == "i." + y["name"] and not e.relocations().get(sec["index"]):
                    ins = leaf_instruction(e.data(sec["index"]))
                    if ins is not None:
                        out[y["name"]] = ins
    return out


def linker_inline(placed, leaves):
    """armlink's --inline, which the game was linked with and arm-none-eabi-ld does not do: an unconditional BL to
    a one-instruction function becomes that instruction (leaf_instruction). Returns {call address: callee} for the
    objdiff targets. The md5 and the per-piece check then compare the result with the original."""
    path = BUILD / "code.bin"
    built = bytearray(path.read_bytes())
    sites = {}
    last, syms = None, []
    for e, addr, relocs in placed_relocations(placed):
        if e is not last:
            last, syms = e, list(e.symbols())
        for off, typ, k in relocs:
            callee = syms[k]["name"]
            if typ not in (R_ARM_PC24, R_ARM_CALL) or callee not in leaves:
                continue
            o = addr - BASE_ADDR + off
            w = struct.unpack_from("<I", built, o)[0]
            if (w & 0xFF000000) != 0xEB000000:  # an unconditional BL only
                continue
            struct.pack_into("<I", built, o, leaves[callee])
            sites[addr + off] = callee
    path.write_bytes(bytes(built))
    return sites


def check(placed, data, functions):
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
    for addr, _obj, sec, size, label in data:
        if is_bss(sec):
            continue  # zeroed at run time: its place was checked when it was placed
        o = addr - BASE_ADDR
        if built[o : o + size] != orig[o : o + size]:
            k = next(i for i in range(size) if built[o + i] != orig[o + i])
            bad.append("%s (%08x): bytes differ from the original at +0x%x" % (label, addr, k))
    if len(built) != len(orig):
        bad.append("the image is %d bytes; the original is %d" % (len(built), len(orig)))
    if bad:
        for line in bad:
            print("  " + line, file=sys.stderr)
        raise BuildError("%d placed C piece(s) do not match the original" % len(bad))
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


def context_deps(srcs, placed):
    """[(name, address, unit, reason)] for every placed function whose bytes differ without the NON_MATCHING context:
    it is absent (inlined into a caller), its data offsets moved (data) or its code changed (inlining)."""
    by_obj = {}
    for addr, obj, sec, _size, name in placed:
        by_obj.setdefault(obj, []).append((addr, sec, name))
    out = []
    for src in srcs:
        if not has_context(src):
            continue
        ec, ep = Elf.load(object_path(src)), Elf.load(object_path(src, "plain"))

        def data_of(e):
            return sorted((s["name"], s["size"], e.data(s["index"])) for s in e.sections if s["name"] in DATA_SECTIONS)

        data_moved = data_of(ec) != data_of(ep)

        def body(e, secname):
            s = next((s for s in e.sections if s["name"] == secname), None)
            if s is None:
                return None
            syms = list(e.symbols())
            rels = sorted(
                (o, t, syms[k]["name"] or e.sections[syms[k]["shndx"]]["name"] if syms[k]["shndx"] < 0xFF00 else "")
                for o, t, k in e.relocations().get(s["index"], [])
            )
            to_data = any(
                e.sections[syms[k]["shndx"]]["name"] in DATA_SECTIONS
                for _o, _t, k in e.relocations().get(s["index"], [])
                if 0 < syms[k]["shndx"] < 0xFF00
            )
            return e.data(s["index"]), rels, to_data

        for addr, sec, name in sorted(by_obj.get(object_path(src), [])):
            a, b = body(ec, sec), body(ep, sec)
            if b is None:
                reason = "absent without the context (inlined into its caller)"
            elif a[:2] == b[:2]:
                continue
            elif data_moved and a[2]:
                reason = "data: its statics move without the context"
            else:
                reason = "code: compiled differently without the context (inlining)"
            out.append((name, addr, str(src.relative_to(ROOT)), reason))
    return out


def setup(placed, inlined=None):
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
    t.inlined_calls = inlined or {}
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
        "--context-deps",
        action="store_true",
        help="list the placed functions whose match depends on the NON_MATCHING context; needs no code.bin",
    )
    args = ap.parse_args()

    if args.clean:
        shutil.rmtree(BUILD, ignore_errors=True)
        return 0
    if not in_container():
        return subprocess.call([str(ROOT / "tools" / "docker-build.sh"), "python3", "compile.py", *sys.argv[1:]])
    if not (ARMCC.exists() and SDK_ARMCC.exists()):
        raise BuildError("no compiler; run tools/setup_toolchain.sh")
    if not ORIG.exists() and not (args.objects or args.context_deps):
        raise BuildError(
            "no %s; extract it from your dump: python3 tools/extract_code.py <dump> orig/us" % ORIG.relative_to(ROOT)
        )

    BUILD.mkdir(parents=True, exist_ok=True)
    srcs = sources()
    objs, compiled, jobs = compile_all(srcs)
    print(
        "compiled %d source files (%d with NON_MATCHING context): %d of %d objects rebuilt, the rest current"
        % (len(srcs), sum(map(has_context, srcs)), compiled, jobs)
    )
    functions = load_functions()
    names = symbols.addresses()
    data_names = data_symbols()
    context = context_functions(srcs)
    placed, data, undefined, removed_refs, ctx = c_functions(
        objs, functions, names, unit_data_symbols(), context, data_names
    )
    if args.context_deps:
        deps = context_deps(srcs, placed)
        for name, addr, src, reason in deps:
            print("  %08x %-44s %s: %s" % (addr, name, src, reason))
        print("%d of %d placed C functions depend on the NON_MATCHING context" % (len(deps), len(placed)))
        return 0
    if args.objects:
        # Committed files only (CI): every C function names a table entry, and every placed one fits it (a context
        # function need not fit yet).
        print(
            "checked %d C functions and %d NON_MATCHING context functions against config/%s/functions.csv"
            % (len(placed), len(ctx), VERSION)
        )
        return 0
    image_size = ORIG.stat().st_size
    leaves = leaf_bodies(objs, functions, names, {c[4] for c in ctx})
    if removed_refs - set(leaves):
        raise BuildError(
            "placed code refers to %s, which symbols/removed.csv says the linker removed"
            % ", ".join(sorted(removed_refs - set(leaves)))
        )
    copies = link_copies(data, unit_data_symbols())
    write_base_and_script(placed, data, undefined, functions, names, data_names, image_size, removed_refs, ctx, copies)
    link()
    branch_nops(placed)
    inlined = linker_inline(placed, leaves)
    print("placed %d C functions (%d bytes)" % (len(placed), sum(p[3] for p in placed)))
    if ctx:
        print("NON_MATCHING context: %d functions compiled, not placed" % len(ctx))
    if inlined:
        print("linker inlining: %d calls to one-instruction functions" % len(inlined))
    print(
        "placed %d C data sections (%d bytes: %d initialised, %d .bss)"
        % (
            len(data),
            sum(d[3] for d in data),
            sum(d[3] for d in data if not is_bss(d[2])),
            sum(d[3] for d in data if is_bss(d[2])),
        )
    )
    if not args.no_check:
        check(placed, data, functions)
    if args.setup:
        setup(placed, inlined)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        print("error: %s" % e, file=sys.stderr)
        sys.exit(1)
