# Blocked on the build

These functions port from zeldaret/mm and are expected to match, but the build can't place them yet.
config/us/phase5_attempts.csv logs them with the outcome `blocked`. Each section says what compile.py
would need to support.

## Resolved: data units and linker inlining

compile.py now places a C file's data at its game addresses and checks its bytes
([`build_pipeline.md`](./build_pipeline.md#data-units)), drops the functions armlink removed
([`build_pipeline.md`](./build_pipeline.md#functions-the-linker-removed)), and emulates armlink's `--inline`
for one-instruction functions ([`build_pipeline.md`](./build_pipeline.md#linker-inlining)). Of the 13
functions this page listed, 11 now match:

| Function | Address | What placed it |
|---|---|---|
| EffectSsBlast_SpawnWhiteCustomScale | 0x451B10 | its colors, `.data` at 0x66ABF4 |
| EffectSsBlast_SpawnWhiteShockwave | 0x23C450 | its colors, at 0x66ABFC; EffectSsBlast_SpawnShockwave removed by the linker |
| Item_CanDropBigFairy | 0x4D1810 | D_801AE194 at 0x67A930 (and func_800A8150, 0x418D08, which reads it) |
| LightContext_RemoveLight | 0x1F1090 | sLightsBuffer, `.bss` at 0x79C6EC; Lights_FreeNode removed by the linker |
| func_8097E384 (Effect_Ss_Kakera) | 0x26EE08 | D_8097EAE4 at 0x66C26C |
| FUN_002a29f8 (candidate func_8097E3C0) (Effect_Ss_Kakera) | 0x2A29F8 | the same |
| FUN_002f4780 (candidate func_8097E400) (Effect_Ss_Kakera) | 0x2F4780 | the same; it inlines FUN_002a29f8, hence the identical bytes |
| SubS_CopyPointFromPath | 0x411C50 | the call to Lib_SegmentedToVirtual inlined as a NOP |
| SubS_CopyPointFromPathList | 0x411808 | the same |
| SubS_CopyPointFromPathCheckBounds | 0x2F3BD8 | the same |
| SubS_GetDistSqAndOrientPath | 0x289B64 | the same |

The two Effect_Ss_Kakera addresses this page gave as "two copies of FUN_002a29f8" are FUN_002a29f8 and
FUN_002f4780, told apart by the file's function table at 0x66C2C8.

## Statics only unported functions use (2)

A file's static data is one section, laid out by `--data-reorder`, and the code reaches each static as
the section's address plus an offset. armcc drops a static nothing in the file refers to. So a function
whose static sits after other statics in the game's section can be placed only once the file has the
functions that use those statics too.

| Function | Address | Its static | What else the section needs |
|---|---|---|---|
| Environment_SetTimeJump | 0x29C800 | sTimeJump, +20 of z_kankyo's `.data` at 0x688648 | the 20 bytes before it: statics only unported z_kankyo functions use |
| CutsceneManager_GetCutsceneEntry | 0x20F804 | sSceneCutsceneList, +4 of z_eventmgr's `.data` at 0x687B8C | sSceneCutsceneCount (+0) and sCutsceneMgr (+0x88), which only CutsceneManager_Init and FindEntranceCsId use |

CutsceneManager_GetCutsceneEntry compiles exact, and with CutsceneManager_Init in the file the section lays
out as the game's (sSceneCutsceneCount +0, sSceneCutsceneList +4, sGlobalCutsceneList +8, sCutsceneMgr
+0x88). But CutsceneManager_Init is 8 words off: the game's `.bss` has a 1-byte static between
sWaitingCutsceneList and sNextCutsceneList. Either function lands once Init or FindEntranceCsId matches.
