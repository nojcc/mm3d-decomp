// Goht. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Boss_Hakugin/z_boss_hakugin.h,
// as far as the functions in this repository read it.
#ifndef MM3D_Z_BOSS_HAKUGIN_H
#define MM3D_Z_BOSS_HAKUGIN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum GohtRockEffectType {
    /* 0 */ GOHT_ROCK_EFFECT_TYPE_BOULDER,
    /* 1 */ GOHT_ROCK_EFFECT_TYPE_STALACTITE
} GohtRockEffectType;

typedef struct GohtRockEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 type; // See GohtRockEffectType
    /* 0x1C */ Vec3s rot;
    /* 0x24 */ f32 scale;
    /* 0x28 */ f32 unk_28; // MM3D's own: EnHakurock_AddRockEffect sets it from its arg4
    /* 0x2C */ s32 unk_2C; // MM3D's own: FUN_00513d28 starts something for the effect only while it is 0
} GohtRockEffect;          // size = 0x30 (mm's 0x28)

#define GOHT_ROCK_EFFECT_COUNT 90 // mm's 180

typedef struct GohtMalfunctionEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ char unk_0C[0x8];
} GohtMalfunctionEffect; // size = 0x14

#define GOHT_MALFUNCTION_NUM_TYPES 5
#define GOHT_MALFUNCTION_EFFECTS_PER_TYPE 15

typedef struct BossHakugin {
    /* 0x0000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x99];
    /* 0x291 */ u8 malfunctionEffectIndex;
    /* 0x292 */ char unk_292[0x146A];
    /* 0x16FC */ GohtRockEffect rockEffects[GOHT_ROCK_EFFECT_COUNT]; // mm's at 0x9F8
    /* 0x27DC */ char unk_27DC[0xB40];
    /* 0x331C */ GohtMalfunctionEffect malfunctionEffects[GOHT_MALFUNCTION_NUM_TYPES]
                                                         [GOHT_MALFUNCTION_EFFECTS_PER_TYPE];
} BossHakugin;

// MM3D only: called by EnHakurock_AddRockEffect with its new effect and the two arguments MM3D adds to it.
void FUN_00513d28(BossHakugin* parent, GohtRockEffect* rockEffect, s32 arg2, s32 arg3); // 0x513D28

#ifdef __cplusplus
}
#endif

#endif
