/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_bgcheck.c: the surface-type getters that MM3D builds on SurfaceType_GetData and calls it from out of
 * line, where z_bgcheck.cpp, which inlines BgCheck_GetCollisionHeader into SurfaceType_GetData as MM3D does, would
 * also inline SurfaceType_GetData into them. Function bodies unchanged; SurfaceType_GetWallType and
 * SurfaceType_GetMaterial are static, as they were in z_bgcheck.cpp. SurfaceType_IsWallDamage returns the flag as
 * `>> 27 & 1` where mm tests `& 0x8000000` with a conditional.
 * FUN_0018fd94 is mm's SurfaceType_GetBgCamIndex; another function has the same code.
 * FUN_001e7708 (0x1E7708) has the body of mm's SurfaceType_GetEcho. FUN_001e86c0 (0x1E86C0) and FUN_002371b4
 * (0x2371B4) give bits 29 and 28 of the second data word; they are written from the game's code. */
#include "global.h"

extern "C" {

// From zeldaret/mm's z_bgcheck.c: each wall type's flags, and each surface material's sound.
extern u32 sWallFlags[32];         // 0x0065C33C
extern u16 sSurfaceSfxOffsets[16]; // 0x0065C3BC

static s32 SurfaceType_GetWallType(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 0) >> 21 & 0x1F;
}

s32 SurfaceType_GetWallFlags(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return sWallFlags[SurfaceType_GetWallType(colCtx, poly, bgId)];
}

s32 SurfaceType_CheckWallFlag0(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return (SurfaceType_GetWallFlags(colCtx, poly, bgId) & WALL_FLAG_0) ? true : false;
}

// mm's SurfaceType_CheckWallFlag1 (functions.csv's candidate)
s32 FUN_001e81c0(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return (SurfaceType_GetWallFlags(colCtx, poly, bgId) & WALL_FLAG_1) ? true : false;
}

// mm's SurfaceType_CheckWallFlag2 (functions.csv's candidate)
s32 FUN_001ec150(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return (SurfaceType_GetWallFlags(colCtx, poly, bgId) & WALL_FLAG_2) ? true : false;
}

static s32 SurfaceType_GetMaterial(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) & 0xF;
}

u16 SurfaceType_GetSfxOffset(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    s32 surfaceMaterial = SurfaceType_GetMaterial(colCtx, poly, bgId);

    if ((surfaceMaterial < 0) || (surfaceMaterial >= ARRAY_COUNT(sSurfaceSfxOffsets))) {
        return SURFACE_SFX_OFFSET_DIRT;
    }

    return sSurfaceSfxOffsets[surfaceMaterial];
}

u32 SurfaceType_GetConveyorDirection(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    u32 data;

    data = SurfaceType_GetData(colCtx, poly, bgId, 1) >> 21;
    if (colCtx->flags & 1) {
        data += 0x20;
    }
    return data & 0x3F;
}

u32 SurfaceType_GetSceneExitIndex(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 0) >> 8 & 0x1F;
}

s32 SurfaceType_GetFloorType(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 0) >> 13 & 0x1F;
}

u32 FUN_00220b3c(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) >> 6 & 0x1F;
}

s32 FUN_001e0f6c(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) >> 18 & 7;
}

s32 SurfaceType_IsWallDamage(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) >> 27 & 1;
}

u32 FUN_0018fd94(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 0) & 0xFF;
}

u32 FUN_001e7708(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) >> 11 & 0x3F;
}

u32 FUN_001e86c0(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) >> 29 & 1;
}

u32 FUN_002371b4(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return SurfaceType_GetData(colCtx, poly, bgId, 1) >> 28 & 1;
}
}
