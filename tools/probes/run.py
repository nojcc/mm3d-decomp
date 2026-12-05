#!/usr/bin/env python3
"""run.py: compile the compiler probes in tools/probes/ and compare them with your code.bin.

Each probe is compiled with several armcc builds and flag sets, and each probe function is
compared byte for byte with the game's function at its address (relocated words aside).
Prints one line per build, flag set and function. Reads only your orig/us/code.bin.

Exit codes: 0 done, 77 no code.bin or no compiler.
"""

import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, ROOT)
import compiler_probe  # noqa: E402
from elf import STT_FUNC, Elf  # noqa: E402
from near_match import plain_name  # noqa: E402

import compile as build  # noqa: E402

BUILDS = ["5.04/b82", "4.1/b894", "4.0/b821"]
GAME_FLAGS = " ".join(build.CFLAGS)
LIB_FLAGS = " ".join(f for f in build.CFLAGS if f not in ("--arm", "-O3", "-Otime", "--cpu=MPCore"))
PROBES = [
    # (source, flag set name, flags, {function: (address, bytes)})
    ("cpp_method.cpp", "game flags", GAME_FLAGS, {"Update": (0x194B4C, 72)}),
    (
        "runtime_thumb.c",
        "game flags, --thumb",
        GAME_FLAGS.replace("--arm", "--thumb"),
        {"guard_acquire": (0x303484, 18), "wcslen_u16": (0x10048A, 18), "wcscpy_u16": (0x100380, 18)},
    ),
    (
        "runtime_thumb.c",
        "--cpu=4T --thumb -O3 -Ospace",
        LIB_FLAGS + " --cpu=4T --thumb -O3 -Ospace",
        {"guard_acquire": (0x303484, 18), "wcslen_u16": (0x10048A, 18), "wcscpy_u16": (0x100380, 18)},
    ),
]


def method_name(name):
    """_ZN14AnimPlayerList6UpdateEv -> Update; _Z13guard_acquirePi -> guard_acquire."""
    if name.startswith("_ZN"):
        i, parts = 3, []
        while i < len(name) and name[i].isdigit():
            j = i
            while name[j].isdigit():
                j += 1
            n = int(name[i:j])
            parts.append(name[j : j + n])
            i = j + n
        return parts[-1] if parts else name
    return plain_name(name)


def main():
    path = os.path.join(ROOT, "orig", "us", "code.bin")
    if not os.path.exists(path) or not build.ARMCC.exists():
        print("probes: need orig/us/code.bin and the compiler (tools/setup_toolchain.sh)")
        return 77
    code = open(path, "rb").read()
    for i, (src, label, flags, targets) in enumerate(PROBES):
        out = "build/probes/%d" % i
        compiler_probe.compile_all([os.path.relpath(os.path.join(HERE, src), ROOT)], BUILDS, flags, [], out)
        for b in BUILDS:
            obj = os.path.join(ROOT, out, "%s__%s.o" % (b.replace("/", "_"), os.path.splitext(src)[0]))
            if not os.path.exists(obj):
                print("%-9s %-30s %s: did not compile" % (b, label, src))
                continue
            e = Elf.load(obj)
            relocs = e.reloc_offsets()
            for s in e.symbols():
                name = method_name(s["name"])
                if s["type"] != STT_FUNC or name not in targets:
                    continue
                addr, size = targets[name]
                start = s["value"] & ~1
                got = e.data(s["shndx"])[start : start + s["size"]]
                want = code[addr - 0x100000 : addr - 0x100000 + size]
                masked = [o - start for o in relocs.get(s["shndx"], ()) if start <= o < start + len(got)]
                same = len(got) == size and all(
                    got[k : k + 2] == want[k : k + 2] or any(m <= k < m + 4 for m in masked) for k in range(0, size, 2)
                )
                print(
                    "%-9s %-30s %-14s 0x%08x %s"
                    % (b, label, name, addr, "exact" if same else "differs (%d bytes, game %d)" % (len(got), size))
                )
    return 0


if __name__ == "__main__":
    sys.exit(main())
