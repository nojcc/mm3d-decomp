// The dust effect actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Eff_Dust/z_eff_dust.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EFF_DUST_H
#define MM3D_Z_EFF_DUST_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EffDust;

typedef void (*EffDustActionFunc)(struct EffDust*, PlayState*);

// MM3D's offsets.
typedef struct EffDust {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ f32 distanceTraveled[64];   // for each particle, normalized: 0.0f to 1.0f
    /* 0x2F8 */ Vec3f initialPositions[64]; // the position of each dust particle
    /* 0x5F8 */ u8 index;
    /* 0x5F9 */ char unk_5F9[0x13];
    /* 0x60C */ EffDustActionFunc actionFunc;
    /* 0x610 */ ActorFunc drawFunc;
} EffDust;

void func_80918D64(EffDust* self, PlayState* play); // 0x57BE80
void func_80918FE4(EffDust* self, PlayState* play); // 0x313F5C
void FUN_003f2d90(Actor* thisx, PlayState* play);   // 0x3F2D90, mm's EffDust_Update
void FUN_003f2d88(Actor* thisx, PlayState* play);   // 0x3F2D88, mm's EffDust_Draw

#ifdef __cplusplus
}
#endif

#endif
