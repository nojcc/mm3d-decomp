// Honey and Darling. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Tg/z_en_tg.h, as far
// as the functions in this directory read it.
#ifndef MM3D_Z_EN_TG_H
#define MM3D_Z_EN_TG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTg;

typedef void (*EnTgActionFunc)(struct EnTg*, PlayState*);

#define HONEY_AND_DARLING_LIMB_MAX 14 // MM3D's count

typedef struct EnTg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnTgActionFunc actionFunc;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ char unk_2E0[0x18];
    /* 0x2F8 */ SkelJoint jointTable[HONEY_AND_DARLING_LIMB_MAX];
    /* 0x5D0 */ SkelJoint morphTable[HONEY_AND_DARLING_LIMB_MAX];
    /* 0x8A8 */ void* models[10]; // MM3D's: the hearts' models
    /* 0x8D0 */ char unk_8D0[0x234];
} EnTg; // size = 0xB04

extern AnimationInfo sEnTgAnimationInfo[];          // 0x00685D8C
extern ColliderCylinderInit sEnTgCylinderInit;      // 0x00685D48
extern CollisionCheckInfoInit2 sEnTgColChkInfoInit; // 0x00685D80
extern DamageTable sEnTgDamageTable;                // 0x0079B9A0

void EnTg_Init(Actor* thisx, PlayState* play);  // 0x2E86E0
void FUN_0026128c(EnTg* self, PlayState* play); // 0x26128C, mm's EnTg_Idle

#ifdef __cplusplus
}
#endif

#endif
