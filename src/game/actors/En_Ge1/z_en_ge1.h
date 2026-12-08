// A white-clad Gerudo pirate. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ge1/z_en_ge1.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GE1_H
#define MM3D_Z_EN_GE1_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGe1;

typedef void (*EnGe1ActionFunc)(struct EnGe1*, PlayState*);

#define GERUDO_WHITE_STATE_DISABLE_MOVEMENT (1 << 3)

typedef struct EnGe1 {
    /* 0x000 */ Actor actor;       // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x4]; // mm's picto.validationFunc
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ char unk_254[0x8AA];
    /* 0xAFE */ Vec3s torsoRot;
    /* 0xB04 */ char unk_B04[0x8];
    /* 0xB0C */ s16 eyeIndex;
    /* 0xB0E */ s16 blinkTimer;
    /* 0xB10 */ u16 stateFlags;
    /* 0xB12 */ char unk_B12[0xA];
    /* 0xB1C */ EnGe1ActionFunc actionFunc;
} EnGe1; // size = 0xB20

void EnGe1_Update(Actor* thisx, PlayState* play); // 0x3993F8

#ifdef __cplusplus
}
#endif

#endif
