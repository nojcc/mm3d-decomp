// Wizrobe's flame. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Wiz_Fire/z_en_wiz_fire.h, as far as EnWiz_SetupSmallFlame reads it.
#ifndef MM3D_Z_EN_WIZ_FIRE_H
#define MM3D_Z_EN_WIZ_FIRE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWizFire;

typedef void (*EnWizFireActionFunc)(struct EnWizFire*, PlayState*);

typedef struct EnWizFire {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnWizFireActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x8];
    /* 0x204 */ f32 targetScale;
    /* 0x208 */ Vec3f scaleMod;
    /* 0x214 */ char unk_214[0x8];
    /* 0x21C */ s16 timer;
} EnWizFire;

void EnWiz_SetupSmallFlame(EnWizFire* self, PlayState* play); // 0x337978
void EnWiz_SmallFlame(EnWizFire* self, PlayState* play);      // 0x25160C

#ifdef __cplusplus
}
#endif

#endif
