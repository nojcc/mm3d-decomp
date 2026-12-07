// The spawner of dragonflies, Wallmasters and Skullfish. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Encount1/z_en_encount1.h, as far as it is used. Its fields are mm's, 0xB4 bytes later.
#ifndef MM3D_Z_EN_ENCOUNT1_H
#define MM3D_Z_EN_ENCOUNT1_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnEncount1;

typedef void (*EnEncount1ActionFunc)(struct EnEncount1*, PlayState*);

typedef enum EnEncount1Enemy {
    /* 0 */ EN_ENCOUNT1_GRASSHOPPER,
    /* 1 */ EN_ENCOUNT1_WALLMASTER,
    /* 2 */ EN_ENCOUNT1_SKULLFISH_RESPAWNING,
    /* 3 */ EN_ENCOUNT1_SKULLFISH_PATHING // path required
} EnEncount1Enemy;

typedef struct EnEncount1 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnEncount1ActionFunc actionFunc;
    /* 0x1FC */ Path* path;
    /* 0x200 */ s16 spawnActiveMax;
    /* 0x202 */ s16 spawnActiveCount;
    /* 0x204 */ s16 type;
    /* 0x206 */ s16 spawnTotalCount;
    /* 0x208 */ s16 spawnTotalMax;
    /* 0x20A */ s16 timer;
    /* 0x20C */ s16 spawnTimeMin;
    /* 0x20E */ s16 pathIndex;
    /* 0x210 */ s32 spawnDropTable;
    /* 0x214 */ f32 spawnDistanceMax;
} EnEncount1; // size = 0x218

void EnEncount1_SpawnActor(EnEncount1* self, PlayState* play); // 0x33A3B8

#ifdef __cplusplus
}
#endif

#endif
