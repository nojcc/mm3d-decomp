# Compiler

MM3D was compiled with **ARM Compiler 5.04, build 82** (`armcc`), not the RVCT
4.0 build 821 that Ocarina of Time 3D uses.

**Status: confirmed** (2026-12-05): armcc 5.04 build 82 with `-O3 -Otime`. Two things settle it:

- `tools/flag_probe.py` recompiled all 283 matched C functions under each flag combination. With
  `-O3 -Otime`, 0 differ from `code.bin`; every other combination leaves 126 or more different
  ("Flags" below).
- 5.04 b82 is the only 5.x build in the `decompme/compilers` archive, and the only build of the 14
  there that reproduces all 8 probe functions ("Evidence" below).

Other 5.0x builds (5.03, 5.05, 5.06) are not in the archive and have not been tried.

The status no longer waits on a 1 KB match. Phase 5's 1 KB attempt on 2026-12-05,
`Actor_GetClosestPosOnPath` (`0x4DD77C`, 1084 bytes), did not match: it is 133 words off by
`tools/words_off.py`, mostly in register allocation. The largest matched function is still
`Math3D_TriVsTriIntersect` (`0x502CB8`, 648 bytes, two loops, an inlined callee, float compares).

## Evidence

`tools/compiler_probe.py` compiles C with every 3DS armcc build decomp.me offers
(the `decompme/compilers` archive), masks the words that carry relocations, and
looks for each compiled function at a function entry in MM3D 1.1's `code.bin`.
Everything runs locally; no game code leaves the machine.

The probe source is Ocarina of Time 3D's matched C (zeldaret/oot3d, CC0): 25 files,
135 functions. Eight of them are also in MM3D:

| Build | Functions reproduced (of 8) |
|---|---|
| 4.0 b771, b821 (OoT3D's), b865, b902 | 5 each |
| 4.1 b561, b713, b791, b844, b894, b921, b1049, b1440, b1454 | 5 each |
| **5.04 b82** | **8** |

All fourteen builds in the archive were run on all 25 files. **5.04 b82 is the only
5.x build in the `decompme/compilers` archive**, which is why it is the unique
candidate: other 5.0x builds (5.03, 5.05, 5.06) cannot be ruled out until they are
tried, and could match too. Three functions are reproduced by 5.04 b82 alone:

| Function | MM3D 1.1 |
|---|---|
| `ActorShape_Init` | `0x21E17C` |
| `Actor_ProcessInitChain` | `0x20E988` |
| `Math_Vec3f_Copy` | `0x1FE9B0` |

```bash
O=tools_cache/oot3d   # a clone of zeldaret/oot3d with library/3ds_sdk
python3 tools/compiler_probe.py -I $O/include -I $O/library/3ds_sdk/include \
    -I $O/src/game $O/src/game/z_actor.cpp
```

The binary itself names no compiler: there is no RVCT or ARM Compiler string in
either version. No other project has published MM3D's build.

## Flags

Start from OoT3D's flags:

```
--apcs=//interwork --cpu=MPCore --fpmode=fast --vfe --no_rtti --no_rtti_data
--cpp --arm --force_new_nothrow --signed_chars --multibyte-chars --locale=japanese
--data-reorder --split_sections --forceinline -O3 -Otime
```

- `--multibyte-chars --locale=japanese` are dropped: wibo cannot set up the
  locale, and the flags only change how string literals are read.
- **Flags:** `-O3 -Otime` it is. `tools/flag_probe.py` recompiles every matched C file with the other
  combinations and compares each function with `code.bin` (relocated words masked). On
  2026-12-05, of 283 functions: `-O3 -Otime` 0 differ, `-O2 -Otime` 126, `-O3 -Ospace` 151,
  `-O2 -Ospace` 197. The eight probe functions alone were too small to tell.
- 1.0 and 1.1 use the same build: the probe functions are byte-identical in both.

## C++

The game is C++ (`--cpp`), and its methods compile like its functions. A probe
(`tools/probes/cpp_method.cpp`) writes `AnimPlayerList_Update` (`0x194B4C`, 72 bytes) as a
member function: a loop over the list's players calling each one's `Update` through its vtable
(+0xC), `this` in r0. With the flags above, 5.04 b82 reproduces it exactly (so do the 4.1
builds; 4.0 b821 does not). The flags need nothing extra for methods or virtual calls.

It is now matched C: `src/game/anim_player.cpp`, with `AnimPlayer` and its vtable declared in
`include/z3Dactor.h`. The build places a C++ function by the symbol armcc gives it, from the
`mangled` column of `symbols/functions.csv` ([`src/README.md`](../src/README.md)). A virtual
call through a class with no RTTI still leaves a reference to its type info
(`_ZTI10AnimPlayer`) in the `--vfe` call records; those never reach the image, so the build
only resolves names that placed code refers to.

## Thumb code and the runtime library

All game code is ARM. The image's 248 Thumb functions sit in two runs, 161 from `0x100048` and
87 between `0x2FF1A8` and `0x3045CC`, and they are ARM's runtime library, linked
in from the compiler's own libraries rather than compiled by Grezzo:

| MM3D 1.1 | What it is |
|---|---|
| `0x303484` | `__cxa_guard_acquire` (a local static's first-use guard; 1,226 calls from game code) |
| `0x1007B0` | the C++ ABI's array-constructor loop (`__aeabi_vec_ctor_nocookie_nodtor`'s shape) |
| `0x100380`, `0x10048A` | `wcscpy` and `wcslen` for 16-bit characters |
| `0x100048` | `srand`'s table seeding (55 entries, multiplier 69069) |
| `0x2FF1D0` | printf's padding (`'0'` or `' '` by a flag bit, through the output callback) |

`__aeabi_memclr` (`0x16E4E0`) is ARM code: that routine is hand-written assembly in ARM's
library.

What the library was built with (`tools/probes/runtime_thumb.c`, three of these routines
written as C):

- **An older architecture, for size.** Its register moves are `MOVS Rd, Rm` encoded as
  `LSLS Rd, Rm, #0` (`0x0800`), which compilers emit for ARMv4T and ARMv5TE; for MPCore
  (ARMv6K) armcc emits `MOV Rd, Rm` (`0x4608`). With `--cpu=4T --thumb -O3 -Ospace`, 5.04 b82
  reproduces `__cxa_guard_acquire` and `wcslen` exactly, and `wcscpy`'s instructions with two
  registers swapped. With the game's flags plus `--thumb`, none matches.
- **Not which compiler build.** ARM's own source for these is not public, and the guesses
  reproduce different routines under different builds (4.1 b894 one of three, 4.0 b821 one).

So the Thumb functions, like the SDK ([`sdk.md`](./sdk.md)), are not code to match with the
game's settings. [`runtime_library.md`](./runtime_library.md) classifies all 248: those confirmed
as library are counted apart in the progress report (the `runtime` category), out of the game's
percentage.

```bash
python3 tools/probes/run.py    # compiles both probes with three builds, compares with your code.bin
```

## The SDK

Nintendo's SDK code in the image was not built with 5.04 build 82: the one function compared,
`nn::err::CTR::FatalErr::Throw`, agrees with RVCT 4.1 ([`sdk.md`](./sdk.md)).

## Getting it

`tools/setup_toolchain.sh` downloads `armcc.zip` from the `decompme/compilers`
releases (sha256-pinned) into `tools_cache/` (gitignored). The project never
commits or stores the compiler. The archive has `armcc.exe` only, no `armasm`,
`armlink` or `fromelf`, so the build assembles and links with GNU binutils
(`arm-none-eabi-as`, `ld`) instead of OoT3D's armlink scatter file.

It runs under wibo in the build image (`tools/docker-build.sh`), like decomp.me.
