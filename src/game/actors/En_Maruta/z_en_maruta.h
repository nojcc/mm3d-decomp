// The training log actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Maruta/z_en_maruta.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MARUTA_H
#define MM3D_Z_EN_MARUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMaruta;

typedef void (*EnMarutaActionFunc)(struct EnMaruta*, PlayState*);

typedef struct EnMaruta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMarutaActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ Vec3f recoilSpinAxis;
    /* 0x260 */ Vec3f* relativeHitboxPoints;
    /* 0x264 */ Vec3f hitboxPoints[8];
    /* 0x2C4 */ Vec3f centerPos;
    /* 0x2D0 */ s32 shape;
    /* 0x2D4 */ s32 lowestPointIndex;
    /* 0x2D8 */ s16 recoilSpinAngle;
    /* 0x2DA */ s16 recoilSpinRate;
    /* 0x2DC */ s16 endingBounces;
    /* 0x2DE */ s16 timer;
    /* 0x2E0 */ s16 isRetracting;
} EnMaruta;

void EnMaruta_InPositionWhole(EnMaruta* self, PlayState* play);     // 0x2E41C8
void EnMaruta_RetractWhole(EnMaruta* self, PlayState* play);        // 0x362930
void EnMaruta_RiseThroughFloor(EnMaruta* self, PlayState* play);    // 0x3628E4
void EnMaruta_RetractAfterCut(EnMaruta* self, PlayState* play);     // 0x2B6F90
void EnMaruta_Flatten(EnMaruta* self, PlayState* play);             // 0x3629A8
void EnMaruta_SetupRecoilAfterCut(EnMaruta* self, PlayState* play); // 0x42DACC
void EnMaruta_Update(Actor* self, PlayState* play);                 // 0x42D828

#ifdef __cplusplus
}
#endif

#endif
