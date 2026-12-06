# Blocked on the build

These functions port from zeldaret/mm and are expected to match, but the build can't place them yet.
config/us/phase5_attempts.csv logs them with the outcome `blocked`. Each section says what compile.py
would need to support.

## Static data of their own file (9)

Each one reads data that mm keeps `static` in the same file, either directly or through a static
callee that MM3D inlines. Following the review rule, the data stays in its file: no `extern` in a
header and no declaration outside the file. compile.py now places only code sections (`i.<function>`).
Any other allocated section from a C object stops the build with "C data is not placed yet". The address
in the table is the literal-pool word in the game's function.

| Function | Address | Reads (mm name) | Data at |
|---|---|---|---|
| EffectSsBlast_SpawnWhiteShockwave | 0x23C450 | sPrimColor, sEnvColor | 0x66ABFC |
| EffectSsBlast_SpawnWhiteCustomScale | 0x451B10 | sPrimColor, sEnvColor | the same pair |
| Item_CanDropBigFairy | 0x4D1810 | the drop table of func_800A8150, inlined | 0x67A930 |
| LightContext_RemoveLight | 0x1F1090 | sLightsBuffer, through Lights_FreeNode, inlined | 0x79C6EC |
| Environment_SetTimeJump | 0x29C800 | sTimeJump | 0x688648 |
| CutsceneManager_GetCutsceneEntry | 0x20F804 | sCutsceneMgr and the global cutscene list, through CutsceneManager_GetCutsceneEntryImpl, inlined | 0x687B8C, 0x687B94 |
| func_8097E384 (Effect_Ss_Kakera) | 0x26EE08 | D_8097EAE4 | 0x66C26C |
| func_8097E3C0 (Effect_Ss_Kakera, two copies) | 0x2A29F8, 0x2F4780 | D_8097EAE4 | 0x66C26C |

What the build needs: **data units**. Today a C object's `.data`, `.constdata` or `.bss` section is
an error. Placement would work like this:

1. Each static object is named at its game address in symbols/data.csv, owned by the file that defines it.
2. compile.py places those sections at that address, so the function's literal-pool relocation resolves to it.
3. The object's initial bytes are checked against code.bin, and `.bss` is checked for size only.

The same unit lets the file's other functions that read the data be placed as well.

Day 1 also filed Play_FillScreen (0x486C38) here. Its data at 0x66889C is `gRegEditor`, which
include/z3Dregs.h already declares, and its stores are mm's `R_PLAY_FILL_SCREEN_*` (MREG 64 to 68).
It matched on day 2 and is no longer blocked.

## Callee folded by armlink --inline (4)

| Function | Address | Folded callee |
|---|---|---|
| SubS_CopyPointFromPath | 0x411C50 | Lib_SegmentedToVirtual |
| SubS_CopyPointFromPathList | 0x411808 | Lib_SegmentedToVirtual |
| SubS_CopyPointFromPathCheckBounds | 0x2F3BD8 | Lib_SegmentedToVirtual |
| SubS_GetDistSqAndOrientPath | 0x289B64 | Lib_SegmentedToVirtual |

MM3D's Lib_SegmentedToVirtual returns its argument: one instruction and a return. Where mm calls
it, the game has `mov r0, r0` in place of the `bl`. That is armlink's `--inline`, which replaces a call to
a one-instruction leaf function with that instruction. armcc emits the `bl`, so the object is one word
off where the call stands, and the function can't be written to match.

What the build needs: **linker inlining**, done one of two ways:

- link with armlink and its `--inline` option, then compare the linked image;
- or apply the same rule when placing: when a `bl` targets a function whose code is one instruction
  followed by `bx lr`, write that instruction in place of the `bl`, then check the bytes as usual.

The second way stays inside compile.py's per-function placement. It applies only to callees the table
marks as one-instruction leaves.
