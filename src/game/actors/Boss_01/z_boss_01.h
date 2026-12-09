// Odolwa. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Boss_01/z_boss_01.h, as far as the
// functions in this directory read it.
#ifndef MM3D_Z_BOSS_01_H
#define MM3D_Z_BOSS_01_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Boss01 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ s16 frameCounter;
    /* 0x01FA */ char unk_01FA[0x16A];
    /* 0x0364 */ f32 additionalVelocityX;
    /* 0x0368 */ f32 additionalVelocityZ;
    /* 0x036C */ char unk_036C[0x1044];
    /* 0x13B0 */ Vec3f feetPos[2];
} Boss01;

extern Color_RGBA8 sBoss01DustPrimColor; // 0x0065E438, mm's sDustPrimColor
extern Color_RGBA8 sBoss01DustEnvColor;  // 0x0065E43C, mm's sDustEnvColor

void Boss01_SpawnDustAtFeet(Boss01* self, PlayState* play, u8 dustSpawnFrameMask); // 0x53808C

#ifdef __cplusplus
}
#endif

#endif
