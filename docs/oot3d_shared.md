# Code shared with Ocarina of Time 3D and the N64 game

Addresses are USA 1.1. Grezzo built both 3DS Zelda games on one engine, and
[zeldaret/oot3d](https://github.com/zeldaret/oot3d) (CC0) has matched part of it in C. A function
found here compiles from that C, or from the N64 Majora's Mask C
([zeldaret/mm](https://github.com/zeldaret/mm), CC0), with armcc 5.04 b82 to MM3D's bytes. The
build checks it (`python3 compile.py`). A whole-function byte match is the evidence for the name:
the code does what the OoT3D or N64 function of that name does, in the same instructions.

## How they were found

`tools/compiler_probe.py` compiles OoT3D's 25 matched files (135 functions) and looks for each
function's bytes at an MM3D function entry: 8 are there unchanged. Then each compiled function was
compared with every MM3D function of similar size, with load/store offsets and branch targets left
out of the comparison. A function that differs only in offsets is the same code over a different
struct layout: the offsets MM3D uses give the layout, and the C compiles to MM3D's bytes once
the headers in `include/` have it.

The N64 game's `src/code/z_lib.c` (61 functions, compiled as C behind a small header that stands
in for the N64 one) was put through the same probe: 23 functions are in MM3D byte for byte, and
the init chain handlers differ from MM3D's only in reading `InitChainEntry.value` as signed.

## Unchanged from OoT3D

| Function | MM3D 1.1 | OoT3D file |
|---|---|---|
| `ActorShape_Init` | `0x21E17C` | `z_actor.cpp` |
| `ActorShadow_DrawWhiteCircle` | `0x4C6FE4` | `z_actor.cpp` |
| `ActorShadow_DrawHorse` | `0x3C336C` | `z_actor.cpp` |
| `Actor_ProcessInitChain` | `0x20E988` | `z_actor.cpp` |
| `CollisionCheck_SetInfo` | `0x4D642C` | `z_collision_check.cpp` |
| `CollisionCheck_SetInfo2` | `0x4D6454` | `z_collision_check.cpp` |
| `Math_Vec3f_Copy` | `0x1FE9B0` | `z_lib.cpp` |
| `Math_Vec3s_ToVec3f` | `0x1CEFC0` | `z_lib.cpp` |

## Same C over MM3D's layout

| Function | MM3D 1.1 | What it shows |
|---|---|---|
| `Actor_Kill` | `0x22A4C8` | `update` +0x140, `draw` +0x144 (OoT3D +0x13C/+0x140) |
| `Actor_Find` | `0x213C20` | the 12-byte category lists at +0x10, `next` +0x134 (docs/actors.md) |
| `Actor_IsFacingAndNearPlayer` | `0x5116B0` | `yawTowardsPlayer` +0x96, `xzDistToPlayer` +0x9C, `playerHeightRel` +0xA0, `shape.rot.y` +0xC2 |
| `Actor_SetScale` | `0x21E0FC` | `scale` +0x58 |
| `Actor_ApplyDamage` | `0x2285A0` | `colChkInfo` +0xA4: `health` +0xBB, `damage` +0xBC |
| `Actor_IsFacingPlayer` | `0x4E8194` | as `Actor_IsFacingAndNearPlayer` |
| `FUN_00503b04` (candidate `Actor_WorldDistXZToPoint`) | `0x503B04` | `world.pos` +0x24, then a tail call of `Math_Vec3f_DistXZ` |
| `FUN_004e81c4` (candidate `Actor_WorldYawTowardPoint`) | `0x4E81C4` | `world.pos` +0x24, then `Math_Vec3f_Yaw` |
| `FUN_004e81bc` (candidate `Actor_WorldPitchTowardPoint`) | `0x4E81BC` | `world.pos` +0x24, then `Math_Vec3f_Pitch` (the N64 game's) |
| `Math_Vec3f_DistXZ` | `0x236F58` | inline in OoT3D (`z3Dmath.hpp`), a function in MM3D |
| `Math_Vec3f_Yaw` | `0x231084` | likewise; it tail-calls `Math_Atan2S_XY` (`0x1BEEE0`, below) |
| `Math_Vec3f_Pitch` | `0x2364F4` | the N64 game's: `Math_Atan2S_XY(DistXZ(a, b), a->y - b->y)` with `DistXZ` inlined |

`Actor_IsFacingAndNearPlayer` reads OoT3D's `yDistToPlayer` as MM's `playerHeightRel`, the height
difference `Actor_UpdateAll` stores at +0xA0 (docs/actors.md).

## Scene flags

`PlayState.actorCtx.sceneFlags` is at +0x244 of the actor context (`PlayState` +0x22F4). The
`Flags_*` functions compile from the N64 game's C:

| Function | MM3D 1.1 | Field |
|---|---|---|
| `Flags_GetTreasure` | `0x177708` | `chest` (+0x2304 in `PlayState`) |
| `FUN_004c6ea0` (candidate `Flags_SetTreasure`) | `0x4C6EA0` | `chest` |
| `FUN_004d42d4` (candidate `Flags_UnsetTreasure`) | `0x4D42D4` | `chest`; MM3D only, named like `Flags_UnsetClear` |
| `FUN_005001f0` (candidate `Flags_GetAllTreasure`) | `0x5001F0` | `chest` |
| `FUN_005001fc` (candidate `Flags_SetAllTreasure`) | `0x5001FC` | `chest` |
| `Flags_GetClear` | `0x50B708` | `clearedRoom` (+0x2308) |
| `Flags_SetClear` | `0x500208` | `clearedRoom` |
| `FUN_00503ab4` (candidate `Flags_GetClearTemp`) | `0x503AB4` | `clearedRoomTemp` (+0x230C) |
| `FUN_004efda4` (candidate `Flags_SetClearTemp`) | `0x4EFDA4` | `clearedRoomTemp` |
| `Flags_GetSwitch` | `0x176A68` | `switches` (+0x22F4, four words) |
| `Flags_SetSwitch` | `0x494D2C` | `switches` |
| `Flags_UnsetSwitch` | `0x4B13B8` | `switches` |
| `Flags_GetCollectible` | `0x23C7E8` | `collectible` (+0x2310, four words) |
| `Flags_SetCollectible` | `0x4C6EB8` | `collectible` |

Which word is which follows from the "All" pair: only the chest flags have
`FUN_005001f0`/`FUN_005001fc`, and MM3D has them at `0x5001F0`/`0x5001FC` on
+0x2304, next to `Flags_SetClear`. The N64 order (`chest`, `clearedRoom`, `clearedRoomTemp`) then
gives the other two. The four words before `chest` are the switch flags and the four after `clearedRoomTemp` the
collectible flags, as in the N64 game. No `Flags_UnsetClear` or `Flags_UnsetClearTemp` was found;
armlink drops functions nothing references, which would explain it.

Read, not run: none of these names was checked in the running game.

## From the N64 game's z_lib.c

These compile unchanged from zeldaret/mm's `src/code/z_lib.c` (`src/game/z_lib.cpp`):

| Function | MM3D 1.1 | Function | MM3D 1.1 |
|---|---|---|---|
| `Rand_S16Offset` | `0x15E850` | `Math_Vec3f_DistXYZ` | `0x22C2F4` |
| `FUN_001ee1dc` (candidate `Math_Vec3f_Sum`) | `0x1EE1DC` | `Math_Vec3f_DistXYZAndStoreDiff` | `0x22C328` |
| `Color_RGB8_Lerp` | `0x1EE5E0` | `Color_RGBA8_Copy` | `0x22E1B0` |
| `Math_Vec3f_ScaleAndStore` | `0x20BE80` | `Math_Vec3s_Copy` | `0x260A28` |
| `FUN_0020cb54` (candidate `Math_Vec3f_SumScaled`) | `0x20CB54` | `Math_Vec3f_Scale` | `0x2B40E4` |
| `Math_Vec3f_AddRand` | `0x20D574` | `FUN_0044a750` (candidate `Math_Vec3f_DiffY`) | `0x44A750` |
| `Math_Vec3f_Diff` | `0x219358` | `Lib_MemSet` | `0x5182C0` |
| `Math_Vec3f_DistXYZAndStoreNormDiff` | `0x21938C` | `Math_Vec3f_Lerp` | `0x21B8AC` |

The init chain handlers are named by their slot in `sIChainHandlers` (`0x6890A0`), whose order
is the N64 game's (`FUN_00371554` (candidate `IChain_Apply_u8`) first, `IChain_Apply_Vec3s` eleventh):

| Slot | Handler | MM3D 1.1 | Slot | Handler | MM3D 1.1 |
|---|---|---|---|---|---|
| 0 | `FUN_00371554` | `0x371554` | 6 | `IChain_Apply_f32` | `0x32FFBC` |
| 1 | `FUN_00371568` (candidate `IChain_Apply_s8`) | `0x371568` | 7 | `IChain_Apply_f32div1000` | `0x469634` |
| 2 | `FUN_003b6144` (candidate `IChain_Apply_u16`) | `0x3B6144` | 8 | `IChain_Apply_Vec3f` | `0x330024` |
| 3 | `FUN_003b615c` (candidate `IChain_Apply_s16`) | `0x3B615C` | 9 | `IChain_Apply_Vec3fdiv1000` | `0x469660` |
| 4 | `FUN_0032ffdc` (candidate `IChain_Apply_u32`) | `0x32FFDC` | 10 | `IChain_Apply_Vec3s` | `0x32FFF0` |
| 5 | `FUN_00330010` (candidate `IChain_Apply_s32`) | `0x330010` | | | |

armcc reads a plain `int` bit-field as unsigned; the N64 header's `s32 value : 16` compiles to
`lsr`, MM3D's handlers use `asr`, so `InitChainEntry.value` is `int32_t` (signed) in
`include/z3Dactor.h`. `FUN_003b6144` alone needs an `s16` store to sign-extend as MM3D does;
`FUN_003b615c` does not.

Callees named from these matches: `Rand_ZeroOne` (`0x20A6E8`, called by `Rand_S16Offset`),
`Rand_CenteredFloat` (`0x22CDE0`, called three times by `Math_Vec3f_AddRand`), and the ARM
runtime's `__aeabi_memclr` (`0x16E4E0`), which armcc calls for `memset(p, 0, n)`: `Lib_MemSet`'s
`bzero` is that.

Not yet matched from `z_lib.c`: the step and approach functions (`Math_StepToS`,
`Math_SmoothStepToF`, ...), which MM3D has in different forms (the N64 game's frame-rate
divisor, for one, is not there).

## From the N64 game's sys_math3d.c

These compile unchanged from zeldaret/mm's `src/code/sys_math3d.c` (`src/game/sys_math3d.cpp`):

| Function | MM3D 1.1 | Function | MM3D 1.1 |
|---|---|---|---|
| `Math3D_LineSplitRatio` | `0x1D89A8` | `Math3D_Vec3fMagnitude` | `0x224D78` |
| `FUN_001b2d90` (candidate `Math3D_CirSquareVsTriSquareZX`) | `0x1B2D90` | `Math3D_Vec3fDistSq` | `0x1CF034` |
| `Math3D_Dist1DSq` | `0x4A7AB8` | `Math3D_Vec3f_Cross` | `0x4A7AC4` |
| `Math3D_Dist1D` | `0x3B0A78` | `Math3D_PointRelativeToCubeFaces` | `0x512808` |
| `Math3D_Dist2DSq` | `0x435BFC` | `Math3D_PlaneF` | `0x32D754` |
| `Math3D_Dist2D` | `0x2EA84C` | `Math3D_TriVsTriIntersect` | `0x502CB8` (648 bytes) |
| `Math3D_Vec3fMagnitudeSq` | `0x464A20` | `Math3D_LineClosestToPoint` | `0x4E4E3C` |

With MM3D's `IS_ZERO` threshold these also compile unchanged: `Math3D_Cos` (`0x246674`),
`Math3D_CosOut` (`0x26978C`), `Math3D_LineSegMakePerpLineSeg` (`0x23B670`), `Math3D_DistPlaneToPos`
(`0x1ECC64`), `Math3D_PointDistSqToLine2DImpl` (`0x51689C`), `Math3D_PointDistSqToLine2D`
(`0x5143D4`), `FUN_001d9028` (candidate `Math3D_PointDistSqToLineXY`) (`0x1D9028`), `FUN_001d90bc` (candidate `Math3D_PointDistSqToLineYZ`) (`0x1D90BC`)
and `FUN_001c00c0` (candidate `Math3D_PointDistSqToLineZX`) (`0x1C00C0`). So does
`Math3D_TriChkPointParaYNoRangeCheckIntersectInsideTri` (`0x1B2E54`), in its own file, `src/game/sys_math3d_2.cpp`.

`Math3D_PointOnDirectedLine` and `Math3D_Plane` are `static` in the file: MM3D inlines them and
has no copy of its own (`Math3D_PointOnDirectedLine`'s body is `FUN_0020cb54`, `0x20CB54`,
which is already matched from `z_lib.c`). `Math3D_TriVsTriIntersect` names its callee
`Math3D_TriLineIntersect` (`0x1D3F5C`, not decompiled). `Math3D_LineClosestToPoint` was found by
`tools/near_match.py`, which compiled the whole file and compared it with every MM3D function: it
also gives MM3D's `InfiniteLine` (the N64 layout). The body is unchanged, but MM3D's `IS_ZERO`
is `fabsf(f) < 0.0001f` where the N64 game's is `< 0.008f`: the code is identical and only the
constant in the literal pool differs.

## From the N64 game's sys_math_atan.c and z_olib.c

`Math_Atan2S` (`0x1BEEF0`) compiles unchanged from `src/code/sys_math_atan.c`, with
`Math_GetAtan2Tbl` inlined and the table `sATan2Tbl` at `0x656BAA`. The 16 bytes before it
(`0x1BEEE0`) are `Math_Atan2S_XY`: they swap the two arguments and run on into `Math_Atan2S`
(a NOP where a C tail call would branch), so it stays assembly. `Math_Vec3f_Yaw` and
`Math_Vec3f_Pitch` call it, as in the N64 game's `z_lib.c`.

From `src/code/z_olib.c`, unchanged: `OLib_ClampMaxDist` (`0x19107C`), `OLib_Vec3fDist`
(`0x1BF4A8`), `OLib_Vec3fDistXZ` (`0x26E0C4`) and `OLib_Vec3fToVecGeo` (`0x2B40A4`), which names
its callee `OLib_Vec3fToVecSph` (`0x1C84DC`).

## Names from zeldaret/mm

Each of these is mm's function of the same name, over MM3D's layouts. The source file's header
says what MM3D does differently.

| Function | MM3D 1.1 | mm file |
|---|---|---|
| `ObjWarpstone_BeginOpeningCutscene` | `0x30E7B8` | `ovl_Obj_Warpstone/z_obj_warpstone.c` |
| `EffectSsDFire_Init` | `0x3F33F4` | `ovl_Effect_Ss_D_Fire/z_eff_ss_d_fire.c` |
| `func_80BDEA14` | `0x517320` | `ovl_En_Al/z_en_al.c` |
| `EnKnight_Retreat` | `0x54BDCC` | `ovl_En_Knight/z_en_knight.c` |
| `EnCha_Draw` | `0x393F38` | `ovl_En_Cha/z_en_cha.c` |
| `EnTest4_HandleCutscene` | `0x385898` | `ovl_En_Test4/z_en_test4.c` |
| `func_80AF95E8` | `0x260748` | `ovl_En_Pm/z_en_pm.c` |
| `ObjHamishi_Draw` | `0x487838` | `ovl_Obj_Hamishi/z_obj_hamishi.c` |
| `EffectSpark_Update` | `0x41FFD4` | `z_eff_spark.c` |
| `EffectSsFhgFlash_Init` | `0x477264` | `ovl_Effect_Ss_Fhg_Flash/z_eff_ss_fhg_flash.c` |
| `func_808A701C` | `0x51E3DC` | `ovl_En_St/z_en_st.c` |
| `BgDblueWaterfall_Draw` | `0x4EFDFC` | `ovl_Bg_Dblue_Waterfall/z_bg_dblue_waterfall.c` |
| `EnBsb_OverrideLimbDrawOpa` | `0x29CEEC` | `ovl_En_Bsb/z_en_bsb.c` |
| `func_80C0BFE8` | `0x4AE9F0` | `ovl_En_Bsb/z_en_bsb.c` |
| `EnBaba_OverrideLimbDraw` | `0x535308` | `ovl_En_Baba/z_en_baba.c` |
| `EnBbfall_Frozen` | `0x56544C` | `ovl_En_Bbfall/z_en_bbfall.c` |

`Unk158448Page_Ctor` (`0x134144`) is the constructor of a page: the pictures' array is built with
it (`0x126054` to `0x126064`).

## The candidate list

`config/us/candidates.csv` is the list of functions to match next, written by `tools/candidates.py`. It compiles
every C file of zeldaret/mm (`src/code` and `src/overlays`, against mm's own headers, with empty
stubs for what the N64 build generates from the ROM) and every C++ file of zeldaret/oot3d with
MM3D's compiler and flags, then pairs each unmatched `game` function with its closest compiled
function and records the evidence: the instruction-shape score, an exact byte match (relocated
words aside), named callees both call, shared literal-pool constants, the same name, or a location
string naming the same file. Rows the compiler blocks come last, and above them the functions already
tried (a logged near miss, then a skip) come after every untried row; the `attempt` column gives the last
logged outcome. Found pairings come first, exact ones first among them, then by expected bytes per
attempt (size times the size band's match rate in `config/us/match_attempts.csv`, recomputed at every rank). A pairing found with mm's headers but not exact usually needs MM3D's struct
layout (the `Actor` fields differ) before it compiles to the game's bytes.

Each function keeps its three best counterparts, listed with their scores and gaps in the
`alternatives` column. When the attempts log calls a pairing wrong, the next found counterpart is
offered and the row counts as untried again (its evidence starts "runner-up"); a runner-up needs at
least half the immediates to agree, and is never offered against a function that already has a
name of its own. One counterpart can pair with several functions only when their code is the same
bytes (`a copy of`); otherwise the function it fits less well says which one it fits better, and is
not promoted.

```bash
tools/docker-build.sh python3 tools/candidates.py compile
```

```bash
python3 tools/candidates.py rank
```
