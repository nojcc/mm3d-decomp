// Majora. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Boss_07/z_boss_07.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BOSS_07_H
#define MM3D_Z_BOSS_07_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAJORAS_INCARNATION_FOOT_MAX 2

typedef enum MajorasIncarnationDustSpawnPos {
    /* 0 */ MAJORAS_INCARNATION_DUST_SPAWN_POS_FEET,
    /* 1 */ MAJORAS_INCARNATION_DUST_SPAWN_POS_FOCUS
} MajorasIncarnationDustSpawnPos;

typedef struct Boss07 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x8];
    /* 0x0200 */ s16 frameCounter;
    /* 0x0202 */ char unk_0202[0x546A];
    /* 0x566C */ Vec3f incarnationFeetPos[MAJORAS_INCARNATION_FOOT_MAX];
} Boss07; // size = 0x5684 (at least)

void Boss07_Incarnation_SpawnDust(Boss07* self, PlayState* play, u8 dustSpawnFrameMask, u8 spawnPos); // 0x2BF7B4

#ifdef __cplusplus
}
#endif

#endif
