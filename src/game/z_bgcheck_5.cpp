/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_bgcheck.c: SurfaceType_GetMaterial, the out-of-line copy at 0x237588 (z_bgcheck_2.cpp keeps the static
 * copy SurfaceType_GetSfxOffset inlines). It keeps the name FUN_00237588 that include/functions.h declares it by.
 * SurfaceType_IsHorseBlocked (0x5032A0) is mm's only getter of bit 31 of the first word. FUN_001f547c
 * (0x1F547C) is mm's SurfaceType_GetFloorEffect, returning s32 for mm's FloorEffect enum; eleven more game copies
 * share its bytes. FUN_001e8758 (0x1E8758) is mm's SurfaceType_GetFloorProperty2 or
 * SurfaceType_GetFloorProperty: mm's two bodies are the same, and so are the game's copies at 0x1E8758 and 0x4DE2C0
 * (FUN_004de2c0, called from EnFamos_Attack and EnFamos_AttackRebound, where mm calls SurfaceType_GetFloorProperty2).
 * Bodies unchanged. */
#include "global.h"

extern "C" {

s32 FUN_00237588(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) & 0xF;
}

s32 FUN_001f547c(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) >> 4 & 3;
}

u32 SurfaceType_IsHorseBlocked(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 0) >> 31 & 1;
}

s32 FUN_001e8758(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 0) >> 26 & 0xF;
}

s32 FUN_004de2c0(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 0) >> 26 & 0xF;
}
}
