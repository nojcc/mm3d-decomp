# Compiler

MM3D was compiled with **ARM Compiler 5.04, build 82** (`armcc`), not the RVCT
4.0 build 821 that Ocarina of Time 3D uses.

**Status: settled for 1.1** (2026-12-07): armcc 5.04 build 82 with `-O3 -Otime`. Version 1.0 was built by
an earlier 5.04 build: its library is b27's or update 1's (b49), and three functions 1.1 changed match 1.0's
bytes with b27 and 1.1's with b82 from the same C ("5.04 b27 against today's C" below). Where the game copies a
float without doing arithmetic on it, it often copies through integer registers, which no 5.04 build tested
does from plain C; that copy is written with `CopyF32` ("Pure float copies", "The CopyF32 rule" below). Two
things settle the rest:

- `tools/flag_probe.py` recompiled all 283 matched C functions under each flag combination. With
  `-O3 -Otime`, 0 differ from `code.bin`; every other combination leaves 126 or more different
  ("Flags" below).
- 5.04 b82 is the only 5.x build in the `decompme/compilers` archive, and the only build of the 14
  there that reproduces all 8 probe functions ("Evidence" below).

Other 5.0x builds (5.03, 5.05, 5.06) are not in the archive and have not been tried.

The status no longer waits on a 1 KB match. The first 1 KB attempt, on 2026-12-05,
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

## Matrix copies

A draw that starts from a copy of its actor's matrix (`FUN_001fe8a0`, at `0x1FE8A0`) has one of two orders in the game:

| The game's first instructions | The C |
|---|---|
| `sub sp` / `mov r4, r0` / `add r1, r0, #0x14C` / `mov r0, sp` | `MtxF mtx; FUN_001fe8a0(&mtx, &actor->modelMtx);` |
| `mov r4, r0` / `sub sp` / `mov r0, sp` / `add r1, r4, #0x14C` | `Mtx34 mtx(actor->modelMtx);` |

The second needs an inline copy: `Mtx34`'s copy constructor (`include/z3Dmath.h`), which calls `FUN_001fe8a0`. An inline
`operator=` gives the same code, so the two cannot be told apart. An out-of-line copy constructor, reference parameters
and an inline helper that takes the actor all give the first order. 47 draws of the second order match this way.

## Inline helpers

armlink drops an inline function that is called only inline, so the game has no copy of it to find. CONTRIBUTING section
6 says when a one-line getter, setter or helper that mm does not have may stay.

A helper with a branch or several statements cannot be proven either way: written out in the caller, it can give other
code, and nothing in the game says which one Grezzo wrote. 115 such helpers in the placed code were left as they are, so
there is no need to test them again.

## Pure float copies

Where the game only copies a float (to another field, or into a stack `Vec3f` before a call), it moves it
through a core register: `ldr r0, [r4, #0x58]` / `str r0, [r4, #0x60]`. Where the same value also feeds
arithmetic, it uses VFP (`vldr`, `vstr`). 5.04 build 82 uses VFP for both. This is not something a source edit
reaches. The field is an `f32` in every case checked, and `match_attempts.csv` logs the seven near misses
it blocks.

**The probe.** `tools/probes/float_copy.cpp` is plain C:

- a field copied to two others after a call (as `EnWallmas_Die`, `0x555048`);
- a position copied member by member to a stack `Vec3f` (as `EnHitTag_WaitForHit`, `0x58BF84`);
- a control where the copied field also feeds arithmetic (as `0x4AEF04`).

`tools/probes/float_copy.py` classifies how each loads the field, and reads the game's three functions the
same way from your `code.bin`:

| | copy_field | copy_to_stack | control_arith |
|---|---|---|---|
| the game | ldr | ldr | vldr |
| 5.04 b82, the build's flags | vldr | vldr | vldr |

**No option does it.** `float_copy.py --combos` starts from the build's flags and changes one option at a
time:

- every `--fpmode`;
- every `--fpu` and `--cpu` the compiler lists;
- `-O0` to `-O3` with `-Otime` and `-Ospace`;
- 33 documented options on float code or load/store selection: `--apcs=/hardfp` and `/softfp`,
  `--unaligned_access`, `--split_ldm`, `--retain`, `--memaccess`, `--vectorize`, inlining,
  `--no_data_reorder`, `--reduce_paths`, `--library_interface`, `--c90` and `--c99`, among others.

It then tries every pair and triple of the 17 distinct outputs those produce. Of 438 variants, none gives
ldr, ldr, vldr. Every accepted variant gives either vldr, vldr, vldr, or ldr, ldr, ldr: a CPU without
VFP, or `--fpu=SoftVFP`, where the arithmetic leaves VFP too.

**Older builds do it, but match nothing else.** `float_copy.py --builds` runs the probe under every build in
`tools_cache/armcc`, and `flag_probe.py --armcc` recompiles the placed C under each, with the build's flags:

| Build | Probe | Placed functions that differ (of 497) |
|---|---|---|
| 4.0 b771, b821, b865, b902 | vldr, vldr, vldr | 358 |
| 4.1 b561 | vldr, vldr, vldr | 358 |
| 4.1 b713 | **ldr, ldr, vldr** | 222 |
| 4.1 b791, b844, b921, b1049, b1440, b1454 | **ldr, ldr, vldr** | 209 |
| 4.1 b894 | **ldr, ldr, vldr** | 210 |
| **5.04 b82** | vldr, vldr, vldr | **0** |

The game's float copies are what RVCT 4.1 from build 713 on does. The rest of the game is what 5.04 b82 does,
and no 4.1 build comes close.

**A different 5.x build does not explain them.** The 5.04 build 1.0's library points to, b27, copies floats
through VFP as b82 does (below). 5.04 update 1 (b49) is untested; it would have to differ from both b27 and b82
in exactly this, so the project takes the copies as written in the source instead ("The CopyF32 rule").

**Stock 5.04 builds do not start under wibo.** The unmodified `armcc.exe` of 5.04 b27, 5.04 update 1 (b49)
and 5.04 update 2 (b82) all stop at `wibo: call reached missing import PathRemoveFileSpecA from shlwapi`,
right after `GetModuleFileNameA`, under wibo 1.2.0. The archive's b82 differs from the stock b82 in 7 bytes
and never reaches that call. A b27 `armcc.exe` changed in the same 7 places runs (`--vsn`: armcc [5040027]).

**5.04 b27 against today's C.** Version 1.0 links the 5.04 b27 or update 1 (b49) library, 1.1 the b82 one,
so b27 was tested with the build's flags and unchanged C:

- The probe gives vldr, vldr, vldr, as b82 does. The 10 candidates blocked only by a float copy and the 37
  near misses 1 to 3 words off below come out word for word as with b82: none matches.
- `flag_probe.py --armcc` finds 4 of 929 placed functions that differ: `EnTrt_Goodbye`, `func_80B9765C`,
  `func_80B991E4` (2 words each) and `MsgEvent_CheckDay` (21).
- The first three are among the functions 1.1 changed. Against 1.0's code at their 1.0 addresses, b27's
  output is 0 words off and b82's 2; against 1.1, b82's is 0 and b27's 2. The 1.0 to 1.1 change in them is
  the compiler change, b27 (or a build like it) to b82, from the same C.
- `MsgEvent_CheckDay` is the same in 1.0 and 1.1, and b82 matches both; b27 is 15 words off both. So 1.0's
  compiler is not b27 exactly. Update 1 (b49) fits what is known so far, if it already makes b82's choice
  there; a modified b49 would settle it.

The float copies are not explained by any 5.04 build tested: b27 and b82 both keep a copied float in VFP.

**4.1 b1049 against today's C.** Recompiled with the build's flags, unchanged C, measured with
`tools/words_off.py` (the b1049 used is decomp.me's `platforms/n3ds/armcc_41_1049` image, byte-identical to
`tools_cache/armcc/4.1/b1049`):

| Set | Match with b1049 | Same as b82 | Further off than b82 |
|---|---|---|---|
| Placed C functions (`flag_probe.py --armcc`) | 401 of 929 | | 528 differ |
| 10 candidates blocked only by a float copy | 1 (`EnWallmas_Die`, 3 off with b82) | 0 | 9 |
| 37 near misses 1 to 3 words off | 1 (`EnDinofos_Land`, 3 off with b82) | 5 | 31 |

The other blocked candidates were `EnGrasshopper_Fall`, `EnJso2_Appear`, `func_80BA2AB4`, `func_80BD5B04`,
`func_80C16BD4`, `EnRaf_Explode`, `EffectSsBubble_Update` (42 off to 25), `EnWdhand_LungeForPlayer` and
`EnJcMato_Update`. b1049 fixes a pure float copy where nothing else differs, as in `EnWallmas_Die`, but
changes register allocation and scheduling almost everywhere else, so it is no replacement for b82.

**What it means for matching.** Plain C with b82 never gives these copies. `float_copy.py --sites` counts
them in the game: 1,858 copies of a float field through a core register, in 1,029 functions; 340 pure copies
through VFP, in 167 functions; 52 functions have both.

**The CopyF32 rule.** A copy the game makes through a core register is written
`CopyF32(&dst, &src)` (`include/functions.h`: `memcpy(dst, src, sizeof(f32))`), which b82 compiles to the
game's `ldr`/`str`; every other float copy stays a plain assignment (CONTRIBUTING section 6). It was chosen
from five helpers tried on `float_copy.cpp`:

| Helper | Probe (game: int, int, vfp) |
|---|---|
| `CopyF32`, an inline `memcpy` of 4 bytes | **int, int, vfp** |
| a macro copying through `u32` | **int, int, vfp** |
| a Vec3f copy through a 12-byte `memcpy` | vfp, none, vfp (LDM/STM) |
| a Vec3f `operator=` through `u32` words | vfp, int, vfp |
| a Vec3f copy constructor, member-wise | vfp, vfp, vfp |

Used for every float copy in a file, the helper matched 6 of 20 candidates blocked by core-copy, in 20 files,
and broke 11 of 928 placed functions (17 with the macro): the game is not consistent within a file, nor
within a function (52 functions copy both ways). So `CopyF32` goes only where the game's bytes copy through a
core register.

**Per source file.** `float_copy.py --split` sorts the functions with a known source file (a placed unit, a
found counterpart or a location string): 328 have only core-register copies, 17 only pure VFP copies, 10
both. Of the 180 files they come from, 167 have only core-register copies, 3 only VFP copies and 10 both
kinds. Most files copy one way, but not all: whether a file-level habit (a helper or macro Grezzo's code used
in some files) explains the split is open, since only 355 of the 1,144 functions with a float copy have a
known file.

**Whole float structs.** The same split shows in struct assignment. Where the core registers left free
would not hold the struct, the game copies a `Cylinderf` or `Spheref` with VLDM/VSTM. b82 copies it with
LDM/STM and saves registers to do so. The game's `Collider_SetCylinder` (`0x2D8FF4`),
`Collider_SetCylinderType1` and `Collider_SetSphere` are near misses for this reason alone. Where enough
core registers are free, as for the Spheref in `Collider_InitAndSetSphere`, both use LDM/STM (that function
still copies its default tables with VLDM/VSTM).

**Integers held in VFP registers.** The game's compiler also keeps an integer or pointer in a VFP
register across calls. The effect spawners load their last stack argument (`life`, or Hahen's display
list) into s16 with VLDR, save d8, and store it after the calls with VSTR. b82 keeps the value in a core
register, or spills it when none is free. Near misses for this reason: `EffectSsDeadDb_Spawn`,
`EffectSsDeadDd_Spawn`, and mm's `func_800B31BC` (`0x34FE9C`). The `BgCheck_AnyLineTest` copies pass
`outPoly` on from their stack arguments through s1 the same way, with no call between.

**Finding them.** `tools/float_copies.py` detects all three patterns: `core-copy` (a float field through
a core register: a field the function also reads with VLDR, or one of the Actor's f32 fields reached
through its first argument and stored to another or to the stack, so a copy with no float use in the
function, home.pos.y to world.pos.y or world.pos.y to a local Vec3f, is found too; the register must reach the store unchanged, so a field only compared before its register is reused is not a copy), `struct-vfp` (a VLDMIA of two or more single registers stored by a VSTMIA of the same
registers within six instructions) and `int-vfp` (a VLDR from the caller's stack, past the frame the
prologue built, whose register is only stored afterwards: under the hard-float calling convention a float
argument arrives in s0-s15, so a stack argument is an integer or a pointer). `tools/candidates.py rank`
marks a candidate with `struct-vfp` or `int-vfp` blocked by the compiler and names the patterns in its
`blocked` column; `core-copy` no longer blocks (`CopyF32`), but the column still names it so the copy sites
are easy to find. `float_copy.py --sites` counts the functions with each.

```bash
python3 tools/probes/float_copy.py --combos     # the game, the build's flags, the option sweep
python3 tools/probes/float_copy.py --builds     # the probe under every build in tools_cache/armcc
python3 tools/flag_probe.py --armcc tools_cache/armcc/4.1/b1454/bin/armcc.exe
python3 tools/probes/float_copy.py --sites      # the game's float copies, placed and not
python3 tools/probes/float_copy.py --split      # the same, per source file
```

## A NOP between a compare and its branch

b82 itself puts a `nop` between a compare and the conditional branch that reads it in some functions, as in
`bl FUN_004cfac0; cmp r0, #0; nop; beq`. 89 such sites sit in 54 placed functions, among them every end-frame
check (FUN_0022dc60 or FUN_004cfac0) in placed C: EnOkuta_Float, EnOkuta_Appear, EnDg_SlowlyBackUpBeforeAttacking,
EnDg_BarkAtGoron and EnGrasshopper_Dead. It is not a sign of a different compiler, and a function is not blocked by
it: EnPp_Jump and EnSyatekiOkuta_Hide, skipped for it once, match from plain C. What makes b82 emit it is not
settled. In probes it follows an earlier VFP compare that ends in a branch (`vmrs` then `bcs`), but 45 placed
functions have it with no VFP compare at all.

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

### Vec3f by value

`Actor_TrackPlayer` (`0x54AA94`) takes the focus position by value, but none of its 34 callers
passes it in s0-s2, where armcc puts a plain `Vec3f` (as `FUN_001f0738`'s callers do): each copies
it to its own stack through core registers and passes the copy's address. That is how armcc passes
a class with a destructor (the C++ ABI for the ARM architecture). A probe gives the three forms:

| Parameter type | Call |
|---|---|
| plain `Vec3f` | `vldmia` into s0-s2 |
| a class with a destructor | a stack copy by `ldm`/`stm`, its address passed |
| the same, its constructor copying with `CopyF32` | a stack copy by `ldr`/`str` pairs, as the game |

So the parameter is `Vec3fArg` (`include/functions.h`): a `Vec3f` with a destructor, built from a
`Vec3f` with `CopyF32`. armcc b82 stops with an internal fault on any function with a class
parameter declared `extern "C"`, so the game's own declaration had C++ linkage; ours is declared
after the `extern "C"` block and placed by its mangled name. `EnMm3_Update` went from 16 words off,
eight short, to 12 off at the game's length; the other near misses for this reason (`EnRecepgirl_Update`,
`EnSth_Update` and others) have no C in the tree yet.

A function that passes its own `Vec3fArg` on copies it by `ldr`/`str` pairs too (`func_80B14A24`,
`0x4E55F8`; `func_80B14B6C`, `0x4E5584`), so the copy constructor is written out with `CopyF32` as well:
armcc's own copy constructor uses `ldm`/`stm`.

A second pattern, in Grezzo's layout classes, is not `Vec3fArg`. Slot 2 of the class at `0x63C814`
(`0x5FD538`) receives the vector in the stack argument area, with r1-r3 passed through untouched,
and copies it to its own outgoing stack area with `vldmia`/`vstmia` before calling its base class's
slot 2. So the vector is a by-value argument on the stack, behind three core-register arguments.
`Vec3fArg` is 4 words off there: armcc passes it by address. Probes with r1-r3 occupied:

| Parameter type | Where armcc passes it | Copy to a callee's stack |
|---|---|---|
| plain `Vec3f`, a `float[3]` struct, one with a constructor, a base class, private or const members | s0-s2 | none (a tail call) |
| a union of floats and ints, a struct with an int member, more than four floats | the stack | `ldm`/`stm` |
| `Vec3f` in a variadic function | the stack | `ldm`/`stm` |
| `Vec3f` held in s0-s2, passed to a variadic function | the stack | `vstmia` from s0-s2 |

None gives the game's `vldmia` from the incoming stack area. About 12 functions in that hierarchy wait
on this (`compiler: Vec3f by value` in `config/us/match_attempts.csv`).

## Function-local statics

Many of MM3D's functions build a function-local static on first use, behind C++'s guard, where
zeldaret/mm has constant data (`static Vec3f sAccel = { 0.0f, 0.3f, 0.0f };`). 1,226 calls in
the image go to `__cxa_guard_acquire` (`0x303484`), and each guarded block reads:

```
ldr   r0, =<the unit's .data>      ; the guard word, as the section's base plus an offset
ldrb  r0, [r0, #<offset>]
tst   r0, #1
bne   done
ldr   r0, =<guard>
blx   __cxa_guard_acquire          ; Thumb, ARM's runtime library
cmp   r0, #0
beq   done
...                                ; the static's stores, into the unit's .bss
ldr   r0, =<guard>
nop                                ; was bl __cxa_guard_release
done:
```

5.04 b82 emits exactly this, with the project's flags, for a static whose initialiser is not a
constant: one built by a constructor, or from a value known only at run time. A constant
aggregate initialiser of a plain struct is constant data however it is written (a `const f32`
in it, a cast, a value-initialised `Vec3f()` all fold), so the C form is a constructor:
`static Vec3fCtor sAccel(0.0f, 0.3f, 0.0f);` (`include/z3Dmath.h`; `Vec3fCtor` is a `Vec3f`
with a constructor, so `&sAccel` is a `Vec3f*`). Grezzo's own vector type presumably has
constructors; `Vec3f` cannot get one here without making every `Vec3f` aggregate initialiser in
the C an error.

What the build needs, all in place:

- **`__cxa_guard_acquire`** is named in `symbols/functions.csv` at `0x303484`, a Thumb function
  (`config/us/functions.csv`). `compile.py` defines every Thumb function the C calls in `base.s`
  with `.thumb_set` and links with `--use-blx`, so armcc's `bl` becomes the game's `blx` (to a
  linker-script address, which has no type, ld leaves a plain `bl`). `tools/targets.py` writes
  such a call as `bl` in the target object, as armcc's object has it.
- **`__cxa_guard_release` is a NOP.** The game's library is single-threaded: acquire sets the
  guard word itself, and release is `bx lr`, which armlink's `--inline` put in place of every
  call ([`build_pipeline.md`](./build_pipeline.md#linker-inlining)) before `--remove` dropped
  it. `compile.py` lists it in `LIBRARY_LEAVES` (a one-instruction routine no C defines) and
  `symbols/removed.csv`. 1,212 of the 1,226 guarded blocks end in that NOP; the other 14 are
  laid out otherwise, with the NOP still where the release was in those looked at: the block
  moved out of line behind a `bne`, or a static with nothing to store, where `cmp r0, #0` is
  followed by `addne r0, <guard>` and the NOP (`Camera_GetPitchAdjFromFloorHeightDiffs`,
  `0x2BDC48`).
- **Data.** armcc puts the guard word (`_ZGV<name>`, 4 bytes) in the file's `.data` and the
  object in its `.bss` (a partly constant one in `.data`). Both are named in `symbols/data.csv`
  with the unit, like any file static ([`build_pipeline.md`](./build_pipeline.md#data-units)):
  `_ZGVD_80BF7018` at `0x67FAA4`, `D_80BF7018` at `0x79B6A8` (`func_80BF5EBC`, En_Osk). In one
  function the guards come in reverse order of the statics (the last one's guard first), before
  the function's initialised statics; the first function's guards come first.

What still blocks guarded functions:

- **The rest of the unit's `.data`.** A guard at offset +4 or more is reached from the section's
  base, so the file's earlier `.data` (another function's guard, a colour, an init table) must
  be in the unit, from C that references it: a matched or `NON_MATCHING` function, or the
  existing data. `EnInsect_Dig`'s guard is at `0x67EEE8`, +4 from `sInitInsectFlags`, which only
  `EnInsect_Init` reads.

Two kinds of static that once blocked guarded functions are built now, each in its own section below:
statics of inline functions shared across files, and file-scope objects built by a constructor.

```bash
python3 tools/words_off.py OBJ SYMBOL [ADDR [SIZE]]   # a guarded function scores 2 words off per static
                                                      # (the blx and the NOP) until it is linked
```

### Statics of inline functions shared across files

The guards from `0x6B08BC` to `0x6B0B4C`, at the end of `.data`, belong to statics of inline functions that
many files call (27 guards; the other guards are each in one file's `.data`). armcc gives such a static
COMDAT sections of its own, named after its mangled name, with global symbols: `.data__ZZ<...>` holds the
guard (`_ZGVZ<...>`, 4 bytes) and the object too if it is 4 bytes or less (`_ZZ<...>`), `.bss__ZZ<...>`
holds a larger object. Every file that calls the inline function has a copy of the group, and the link
keeps one.

`compile.py` places them like a file's data ([`build_pipeline.md`](./build_pipeline.md#data-units)), with
these differences:

- the objects are named in `symbols/data.csv` with **no unit** (they belong to no one file), by their
  mangled names: `006b0a34,_ZGVZN11UiScreenMgr3GetEvE9sInstance,`;
- a group is placed **once**: GNU `ld`, like armlink, keeps the copy from the object it reads first and
  discards the others, so `compile.py` names in `code.ld` the copy of the object that `code.ld` names first
  (the rule it follows for armcc's `__ARM_common_*` helpers), and stops if the copies disagree on address
  or size;
- `.data__ZZ` is checked against the game's bytes like `.data`; `.bss__ZZ` is checked for its place only.

A singleton whose class has a destructor registers it at its first use with
`__aeabi_atexit(&object, destructor, &__dso_handle)`. In the game `__aeabi_atexit` (`0x303498`) is
`bx lr`, so armlink's `--inline` made every such call a NOP, as it did `__cxa_guard_release`'s; the
call sites read `ldr r0, =object; ldr r2, =0x100000; ldr r1, =destructor; nop`. Both names are in the
symbol files (`__aeabi_atexit` in `symbols/functions.csv`; `__dso_handle`, the image's base `0x100000`,
in `symbols/data.csv`), and the linker inlining ([`build_pipeline.md`](./build_pipeline.md#linker-inlining))
does the rest.

The C form is a class with a static member function that holds the static, as Grezzo's singletons must
have been written:

```cpp
class UiScreenMgr {
public:
    static UiScreenMgr& Get() {
        static UiScreenMgr sInstance;
        return sInstance;
    }
    UiScreenMgr() {
    }
    ~UiScreenMgr(); // 0x1DF7D8, `bx lr`
    ...
};
```

The form matters for an empty class: with the empty inline constructor and the getter as a member, b82
loads the object's address before `__dso_handle` and the destructor, as the game does; a free inline
getter, or no constructor, loads it last (3 words off in `func_80BEE274`). A class whose constructor is out
of line (`SeqPlayerMgr`) passes the object to it first either way.

| Guard | Sites (functions) | Object | Constructor, destructor | In the C |
|---|---|---|---|---|
| `0x6B0A30` | 16 (16) | `0x7CB2D0` | `0x1CA47C`, `0x1CA5AC` | |
| `0x6B0A34` | 100 (76) | `0x6B0A38`, an empty class | inline, `0x1DF7D8` | `UiScreenMgr::Get()` (`include/z3Dui.h`): touch-screen changes |
| `0x6B0A3C` | 137 (109) | `0x7CB49C` | `0x1E0FE8`, `0x1E1030` | `SeqPlayerMgr::Get()` (`include/z3Daudio.h`): where mm issues `SEQCMD_*` |
| `0x6B0A40` | 62 (36) | `0x7CBE1C` | `0x1E1108`, `0x1E1174` | |
| `0x6B0A44` | 5 (5) | `0x7CD980` | `0x179C74`, `0x1634E4` | |
| `0x6B0A48` | 32 (18) | `0x7CDB30` | `0x1D5318`, `0x1D5348` | |
| `0x6B0A4C` | 39 (32) | `0x6B0A50`, an empty class | inline, `0x150294` | |
| `0x6B0AB4` | 11 (11) | `0x7CDB98` | none: six floats (two unit vectors) | |
| `0x6B0ABC` | 59 (56) | `0x7CDBD4` | none: a 3x4 identity matrix | |
| `0x6B0AC0` | 6 (6) | `0x7CDC04` | none: a 4x4 identity matrix | |
| `0x6B0AC4` | 10 (9) | `0x7CDC44` | none: a 3x4 identity matrix | |
| `0x6B0AEC` | 8 (8) | `0x7CDC74` | inline, `0x143760` | |
| `0x6B0B00` | 77 (76) | `0x7CDC9C` | `0x1694E0`, `0x169534` | |
| `0x6B0B48` | 25 (23) | `0x7CDD68` | `0x17F6D0`, `0x17F748` | |
| `0x6B0B4C` | 63 (53) | `0x7CE458` | `0x1F25B8`, `0x1F2674` | |

The other twelve (`0x6B08BC` to `0x6B098C`, `0x6B0AAC`, `0x6B0AB0`, `0x6B0AB8`) have one to three sites
each, all in engine code; they may be statics of one file's inline functions.

### File-scope dynamic initialisers

A file-scope object built by a constructor (`static Vec3fCtor sEnSnowmanDustVelocity(0.0f, 1.5f, 0.0f);`)
has no guard: armcc builds it in a static-constructor function of the file, `__sti___<n>_<file>_<hash>`
(`__sti___16_z_en_snowman_cpp_b44da2cb`; the hash follows the file's first function, and a file without one has none, as
`__sti___14_unk_61b1c8_cpp`; so it changed when `z_en_snowman.cpp` was ported
whole, and the object compiled without the NON_MATCHING context names the same constructor differently when
that function is context; compile.py does not count it a context function then), in a section `i.__sti___...` like any function, and puts a pointer to it in the file's
`.init_array` (one word, relocated `R_ARM_TARGET1`). At start-up `__cpp_initialize__aeabi_` (`0x1009E0`)
calls every entry of the game's table, 144 self-relative words from `0x64AAE8` to `0x64AD28`, in link order
(not address order). The game's static constructors sit together from about `0x618A48` to `0x61B800`,
after its other code.

`compile.py` places both:

- the `__sti___` function by its name in `symbols/functions.csv`, like any function
  (`0061a054,__sti___16_z_en_snowman_cpp_b44da2cb`);
- the `.init_array` word at the table entry that points to that function's address, linked with
  `--target1-rel` so that `ld` writes it self-relative as armlink did, and checked like `.data`.

The object itself is in the unit's `.bss`, named with the unit. `sEnSnowmanDustVelocity` (constructor
`0x61A054`) and En_Tite's `D_80896B44` (`0x6191D8`, in `z_en_tite_4.cpp`) are defined this way.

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

Nintendo's SDK code in the image was not built with 5.04 build 82 but with RVCT 4.1, with the same flags and `--fpu=softvfp`. Files in
`src/sdk/` are compiled with 4.1 b1049 ([`sdk.md`](./sdk.md#the-compiler)). The sound library, in `src/sound/`, was built with 4.1
and hardware floats ([`sdk.md`](./sdk.md#the-sound-librarys-setting)).

## Getting it

`tools/setup_toolchain.sh` downloads `armcc.zip` from the `decompme/compilers`
releases (sha256-pinned) into `tools_cache/` (gitignored). The project never
commits or stores the compiler. The archive has `armcc.exe` only, no `armasm`,
`armlink` or `fromelf`, so the build assembles and links with GNU binutils
(`arm-none-eabi-as`, `ld`) instead of OoT3D's armlink scatter file.

It runs under wibo in the build image (`tools/docker-build.sh`), like decomp.me.
