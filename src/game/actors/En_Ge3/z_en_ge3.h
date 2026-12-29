// Aveil, the Gerudo pirates' leader. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ge3/z_en_ge3.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GE3_H
#define MM3D_Z_EN_GE3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGe3;

typedef void (*EnGe3ActionFunc)(struct EnGe3*, PlayState*);

typedef struct EnGe3 {
    /* 0x000 */ Actor actor;       // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x4]; // mm's picto.validationFunc
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ char unk_254[0x4];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ char unk_2E4[0x820];
    /* 0xB04 */ FaceAnimations faceAnims; // MM3D's
    /* 0xCF4 */ s16 eyeIndex;
    /* 0xCF6 */ s16 blinkTimer;
    /* 0xCF8 */ Vec3s headRot;
    /* 0xCFE */ char unk_CFE[0x16];
    /* 0xD14 */ EnGe3ActionFunc actionFunc;
} EnGe3; // size = 0xD18

void EnGe3_Update(Actor* thisx, PlayState* play); // 0x39978C

#ifdef __cplusplus
}
#endif

#endif
