#!/usr/bin/env python3
"""progress_categories.py: which functions are not the game's own code, for the progress report.

The report splits .text into three categories, the way God Hand's keeps CRI's middleware
apart, so the game's percentage counts only code Grezzo wrote:

  runtime   ARM's runtime library (docs/runtime_library.md). Seeds: the Thumb routines
            config/us/runtime_library.csv names with confidence `confirmed`.
  sdk       Nintendo's SDK (docs/sdk.md). Seeds: ARM functions with a system call (svc) other
            than the ones the SDK's inline wrappers put into game code too (INLINE_SVCS), or a
            read of the thread-local-storage register (mrc p15, 0, rX, c13, c0, 3), less the
            game's own functions, and
            functions whose name marks them as the SDK's (an `nn` C name such as
            nngxRunCmdlist, a method of its input readers, a mangled nn:: name, or a string naming
            nn::).
  game      everything else.

From the seeds, tools/callgraph.py's closure() adds every function that only categorised code
reaches (calls, tail branches, veneers, address-takes, literal-pool pointers; a pointer in a
data table keeps a function out): to `runtime` if it is Thumb or only the runtime reaches it,
else to `sdk`. Nothing the game reaches is added, and the game's known functions (anchored by
a location string, or named, and not the SDK's by name), and every function whose code reaches
one, never are: the SDK does not call the game, so a function that does is the game's even with
an inlined svc. That also stops the closure at the game's entry points (the SDK's startup calls
the game's main).

Writes config/us/progress_categories.csv (address,category); a function not listed is game.
tools/targets.py reads it to put each unmatched function in a unit of its category.

Reads: orig/us/code.bin (not committed), config/us/functions.csv,
config/us/runtime_library.csv, config/us/matched.csv, symbols/functions.csv.

Usage:
  python3 tools/progress_categories.py           regenerate the CSV
  python3 tools/progress_categories.py --check   exit 1 if the committed CSV differs
  python3 tools/progress_categories.py --stats   print the seeds and the closure, by category

Exit codes: 0 done (or up to date), 1 --check found a difference, 77 no code.bin.
"""

import argparse
import csv
import io
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import arm_scan  # noqa: E402
import callgraph  # noqa: E402

import symbols  # noqa: E402

BASE = 0x100000
CODE = os.path.join(ROOT, "orig", "us", "code.bin")
OUT = os.path.join(ROOT, "config", "us", "progress_categories.csv")


# System calls the SDK's header-inline wrappers make, so they compile into game code too:
# SleepThread (0x0A), ReleaseMutex (0x14), SignalEvent (0x18), ClearEvent (0x19), CloseHandle
# (0x23, in a handle object's destructor), WaitSynchronization1 (0x24), GetSystemTick (0x28).
# Game functions (Game_Loop, Play_Main, Actor_UpdateAll...) hold these and no other.
INLINE_SVCS = frozenset((0x0A, 0x14, 0x18, 0x19, 0x23, 0x24, 0x28))


def sdk_markers(code, table, strong_only=False):
    """ARM functions whose code (not their literal pool) has an svc or reads the TLS register.
    strong_only: only an svc outside INLINE_SVCS, or the TLS read (the IPC command buffer is
    thread-local; every IPC request, svc 0x32, reads it)."""
    out = set()
    for r in table:
        if r["thumb"]:
            continue
        a, size = r["address"], r["size"]
        pool = arm_scan.pool_words(code, BASE, a, size)
        for k in range(size // 4):
            if k in pool:
                continue
            (w,) = struct.unpack_from("<I", code, a - BASE + 4 * k)
            svc = (w & 0xFF000000) == 0xEF000000  # svc (AL)
            if (w & 0x0FFF0FFF) == 0x0E1D0F70 or (svc and not (strong_only and (w & 0xFFFFFF) in INLINE_SVCS)):
                out.add(a)
                break
    return out


def sdk_names(code, table):
    """Functions the SDK's own names identify: an `nn` C name (nngx..., nnsnd...), a method of an
    input reader class (SDK_CLASSES) or a mangled nn:: name in symbols/functions.csv, or a function
    whose literal pool points at a string naming nn:: (USA 1.1's image has no such string)."""
    entries = {r["address"] for r in table}
    out = {r["vaddr"] for r in symbols.load() if is_sdk_name(r["name"], r["mangled"])}
    out |= set(SDK_UNNAMED_METHODS) | set(SDK_STEREO_CAMERA)
    out &= entries
    strings = set()
    i = code.find(b"nn::")
    while i >= 0:
        strings.add(BASE + code.rfind(b"\0", 0, i) + 1)
        i = code.find(b"nn::", i + 1)
    if strings:
        for r in table:
            a, size = r["address"], r["size"]
            for off in range(0, size - 3, 4):
                if arm_scan.word(code, BASE, a + off) in strings:
                    out.add(a)
                    break
    return out


# The SDK's input reader classes the project names functions after (docs/motion.md, docs/ui.md):
# their methods are the SDK's, whoever calls them.
SDK_CLASSES = ("GyroscopeReader_", "TouchPanelReader_")

# Methods of those two readers that have no confirmed name (docs/sdk.md, "Purpose known, name not known").
SDK_UNNAMED_METHODS = (0x108500, 0x10850C, 0x114618, 0x1144EC, 0x122650)

# The SDK's stereo camera code, none of it with a confirmed name (docs/sdk.md, the same section): it sits among the
# service functions, and 0x1230DC reads the 3D slider from the shared page.
SDK_STEREO_CAMERA = (0x122EFC, 0x122FE8, 0x12308C, 0x1230DC, 0x123414)

# The SDK's functions named from OoT3D's code that belong to no class (docs/sdk.md, "Names from OoT3D's code").
SDK_FUNCTIONS = ("OrthonormalizeDirection",)

# Classes of the SDK's the project declares under placeholder names, by the start of their methods' mangled names:
# the file class (vtable 0x63AE28) and its IPC client, whose commands are the FS service's (0x0802 read, 0x0804 and
# 0x0805 size, 0x080A priority).
SDK_MANGLED = ("_ZN9Unk63AE28", "_ZN15Unk63AE28Client")


# The C++ library's global operator new and delete: naming one (so placed code can call it) does not make it
# the game's, and what it calls stays the runtime's.
LIBRARY_OPERATORS = ("_Znw", "_Zna", "_Zdl", "_Zda")


# A name that is only an address.
AUTO_NAME = re.compile(r"^FUN_[0-9a-f]{8}$")


# Names from libctru or Azahar (docs/sdk.md, "Service commands and system calls"): system calls, service commands by
# their service, and the functions that open, close or submit to a service.
LIBCTRU_NAME = re.compile(
    r"^(svc[A-Z]|srv[A-Z]|gsp[A-Z]|ndspi?[A-Z]|__sync_init$|(cfgu|dsp|hid|ndmu|ptmu|y2r)(Init|Exit)|threadCreate$"
    r"|(APT|CAMU|CFGU|DSP|ERRF|FSFILE|FSUSER|GSPGPU|GX|HIDUSER|IRUSER|NDMU|PTMU|Y2RU)_"
    r"|(LightEvent|LightLock|LightSemaphore|RecursiveLock)_)"
)


def is_sdk_name(name, mangled=""):
    return bool(
        LIBCTRU_NAME.match(name)
        or name.startswith(("nn", *SDK_CLASSES))
        or name in SDK_FUNCTIONS
        or mangled.startswith(("_ZN2nn", *SDK_MANGLED))
    )


def game_functions():
    """Functions known to be the game's: anchored to a game source file by a location string
    (config/us/source_attribution.csv), or named in symbols/functions.csv with a name that is
    not the SDK's and not a library operator (every matched C function is named). A FUN_<address> row for a function
    that is not matched (config/us/matched.csv) says nothing: it is there so that placed code can call it, and an SDK
    or library routine placed code calls is still theirs. Nor does one whose candidate name is libctru's. The SDK's inline functions (svc
    SleepThread, svc GetSystemTick, the TLS read) compile into game code, so a marker alone
    does not make a function the SDK's: these are never seeds and never join."""
    out = set()
    with open(os.path.join(ROOT, "config", "us", "source_attribution.csv")) as f:
        out |= {int(r["function"], 16) for r in csv.DictReader(f)}
    with open(os.path.join(ROOT, "config", "us", "matched.csv")) as f:
        matched = {int(r["address"], 16) for r in csv.DictReader(f)}
    out |= {
        r["vaddr"]
        for r in symbols.load()
        if not is_sdk_name(r["name"], r["mangled"])
        and not LIBCTRU_NAME.match(r["candidate"])
        and not r["mangled"].startswith(LIBRARY_OPERATORS)
        and (r["vaddr"] in matched or not AUTO_NAME.match(r["name"]))
    }
    return out


def runtime_seeds():
    path = os.path.join(ROOT, "config", "us", "runtime_library.csv")
    with open(path) as f:
        return {int(r["address"], 16) for r in csv.DictReader(f) if r["confidence"] == "confirmed" and r["name"]}


def categories(code):
    """(categories, seeds): address -> runtime or sdk for every function not in game."""
    table = callgraph.load_table()
    refs, data = callgraph.references(code, table)
    named_sdk = sdk_names(code, table)
    runtime = runtime_seeds()
    # a library routine named so that placed code can call it is still the library's, and so is what calls it
    game = callers_of(refs, game_functions() - named_sdk - runtime, named_sdk | runtime)
    seeds = {a: "runtime" for a in runtime}
    for a in (sdk_markers(code, table, strong_only=True) - game) | named_sdk:
        seeds.setdefault(a, "sdk")
    merged = callgraph.merged_pieces(code, table)
    glue = callgraph.veneers(code, table)
    return callgraph.closure(table, refs, data, seeds, game - set(seeds), merged, glue), seeds


def callers_of(refs, known, stop):
    """The known game functions and every function whose code reaches one (calls, branches to,
    or takes its address), transitively: the SDK and the runtime do not call the game's code, so
    a function that does is the game's, svc or not. Literal-pool pointers do not count, and an
    SDK function by name (stop) is never added."""
    game = set(known)
    todo = list(game)
    while todo:
        f = todo.pop()
        for s, kind in refs.get(f, ()):
            if kind != "pointer" and s not in game and s not in stop:
                game.add(s)
                todo.append(s)
    return game


def render(code):
    cats, _seeds = categories(code)
    buf = io.StringIO()
    w = csv.writer(buf, lineterminator="\n")
    w.writerow(["address", "category"])
    w.writerows(("%08x" % a, c) for a, c in sorted(cats.items()))
    return buf.getvalue()


def stats(code):
    cats, seeds = categories(code)
    table = callgraph.load_table()
    size = {r["address"]: r["code"] for r in table}
    low = sdk_markers(code, table)
    strong = sdk_markers(code, table, strong_only=True)
    refs, _data = callgraph.references(code, table)
    named_sdk = sdk_names(code, table)
    runtime = runtime_seeds()
    game = callers_of(refs, game_functions() - named_sdk - runtime, named_sdk | runtime)

    def line(label, fs):
        print("%-17s %5d functions %8d code bytes" % (label, len(fs), sum(size[a] for a in fs)))

    line("svc/TLS any", low)
    line("  game's own", low & game)
    line("  inline svc only", low - strong - game)
    line("  strong markers", strong - game)
    line("named SDK", named_sdk)
    for name, d in (("seeds", seeds), ("closure", cats)):
        for c in ("runtime", "sdk"):
            fs = [a for a, k in d.items() if k == c]
            print("%-8s %-8s %5d functions %8d code bytes" % (name, c, len(fs), sum(size[a] for a in fs)))


def load(path=OUT):
    """address -> category for every function not in `game` (missing file: none)."""
    if not os.path.exists(path):
        return {}
    with open(path) as f:
        return {int(r["address"], 16): r["category"] for r in csv.DictReader(f)}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true", help="compare with the committed CSV, write nothing")
    ap.add_argument("--stats", action="store_true", help="print the seeds and the closure, by category")
    args = ap.parse_args()
    if not os.path.exists(CODE):
        print("progress_categories: no orig/us/code.bin; extract it with tools/extract_code.py")
        return 77
    with open(CODE, "rb") as f:
        code = f.read()
    if args.stats:
        stats(code)
        return 0
    new = render(code)
    old = open(OUT).read() if os.path.exists(OUT) else None
    rel = os.path.relpath(OUT, ROOT)
    if old == new:
        print("progress_categories: %s is current" % rel)
        return 0
    if args.check:
        print("progress_categories: %s is stale (python3 tools/progress_categories.py)" % rel)
        return 1
    with open(OUT, "w") as f:
        f.write(new)
    print("progress_categories: wrote %s" % rel)
    return 0


if __name__ == "__main__":
    sys.exit(main())
