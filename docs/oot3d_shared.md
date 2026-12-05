# Code shared with Ocarina of Time 3D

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
`include/z3D.h` has it.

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
| `Actor_WorldDistXZToPoint` | `0x503B04` | `world.pos` +0x24, then a tail call of `Math_Vec3f_DistXZ` |
| `Actor_WorldYawTowardPoint` | `0x4E81C4` | `world.pos` +0x24, then `Math_Vec3f_Yaw` |
| `Actor_WorldPitchTowardPoint` | `0x4E81BC` | `world.pos` +0x24, then `Math_Vec3f_Pitch` (the N64 game's) |
| `Math_Vec3f_DistXZ` | `0x236F58` | inline in OoT3D (`z3Dmath.hpp`), a function in MM3D |
| `Math_Vec3f_Yaw` | `0x231084` | likewise; it tail-calls `Math_Atan2S` (`0x1BEEE0`, not decompiled) |
| `Math_Vec3f_Pitch` | `0x2364F4` | the N64 game's: `Math_Atan2S(DistXZ(a, b), a->y - b->y)` with `DistXZ` inlined |

`Actor_IsFacingAndNearPlayer` reads OoT3D's `yDistToPlayer` as MM's `playerHeightRel`, the height
difference `Actor_UpdateAll` stores at +0xA0 (docs/actors.md).

## Scene flags

`PlayState.actorCtx.sceneFlags` is at +0x244 of the actor context (`PlayState` +0x22F4). The
`Flags_*` functions compile from the N64 game's C:

| Function | MM3D 1.1 | Field |
|---|---|---|
| `Flags_GetTreasure` | `0x177708` | `chest` (+0x2304 in `PlayState`) |
| `Flags_SetTreasure` | `0x4C6EA0` | `chest` |
| `Flags_UnsetTreasure` | `0x4D42D4` | `chest`; MM3D only, named like `Flags_UnsetClear` |
| `Flags_GetAllTreasure` | `0x5001F0` | `chest` |
| `Flags_SetAllTreasure` | `0x5001FC` | `chest` |
| `Flags_GetClear` | `0x50B708` | `clearedRoom` (+0x2308) |
| `Flags_SetClear` | `0x500208` | `clearedRoom` |
| `Flags_GetClearTemp` | `0x503AB4` | `clearedRoomTemp` (+0x230C) |
| `Flags_SetClearTemp` | `0x4EFDA4` | `clearedRoomTemp` |

Which word is which follows from the "All" pair: only the chest flags have
`Flags_GetAllTreasure`/`Flags_SetAllTreasure`, and MM3D has them at `0x5001F0`/`0x5001FC` on
+0x2304, next to `Flags_SetClear`. The N64 order (`chest`, `clearedRoom`, `clearedRoomTemp`) then
gives the other two. The four words before `chest` are the N64 game's switch flags by position;
no function here reads them yet. No `Flags_UnsetClear` or `Flags_UnsetClearTemp` was found;
armlink drops functions nothing references, which would explain it.

Read, not run: none of these names was checked in the running game.
