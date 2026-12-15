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

// A global object at 0x006A3A48 whose type is not known yet. The fields are the ones matched code reads or writes:
// FUN_001ccdb4 and FUN_00105e34 load and store the AnimTargetMgr pointer at +0, and global_word_loads.cpp has a getter
// for each word after it. Its size is not known; the next symbol is at 0x006A3DD8.
typedef struct UnkData_006A3A48 {
    /* 0x00 */ struct AnimTargetMgr* unk_00; // AnimPlayer's destructor hands its targets back to it
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ void* unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ void* unk_20;
    /* 0x24 */ u32 unk_24;
} UnkData_006A3A48;
extern UnkData_006A3A48 D_006A3A48;

#ifdef __cplusplus
}
#endif

#endif
