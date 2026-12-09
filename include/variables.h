// The game's globals, as far as decompiled code refers to them. Addresses are in
// symbols/data.csv.
#ifndef MM3D_VARIABLES_H
#define MM3D_VARIABLES_H

#include "z3D.h"

#ifdef __cplusplus
extern "C" {
#endif

extern Color_RGBA8 gWhiteColor;
extern Vec3f gZeroVec3f; // 0x0076F51C
extern Vec3s gZeroVec3s; // 0x00656BA4
extern u16 sATan2Tbl[];  // sys_math_atan.c's arctangent table
// mm's sAnimationInfo of z_en_akindonuts.c; the Akindonuts, Sellnuts and Scopenuts code all read this one
// table.
extern AnimationInfoS sEnAkindonutsAnimationInfo[]; // 0x00682DB0
extern AnimationInfoS sEnTrtAnimationInfo[];        // 0x00686508, mm's sAnimationInfo of z_en_trt.c
extern s16 gDungeonBossWarpSceneId;                 // 0x006688AA, the boss room the player left by a blue warp

#ifdef __cplusplus
}
#endif

#endif
