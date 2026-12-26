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
    /* 0x1FC */ u8 hitByIceArrow;
    /* 0x1FD */ char unk_1FD[0x3];
    /* 0x200 */ f32 scale;
    /* 0x204 */ f32 targetScale;
    /* 0x208 */ Vec3f scaleMod;
    /* 0x214 */ s16 action; // EN_WIZ_FIRE_ACTION_*
    /* 0x216 */ s16 type;   // EN_WIZ_FIRE_TYPE_*
    /* 0x218 */ u8 hasSpawnedSmallFlame;
    /* 0x219 */ char unk_219[0x1];
    /* 0x21A */ s16 isIceType;
    /* 0x21C */ s16 timer;
    /* 0x21E */ union {
        s16 poolTimer;
        s16 increaseLowestUsedIndexTimer;
    };
    /* 0x220 */ s16 steamSpawnTimer;
    /* 0x222 */ s16 lowestUsedIndex;
    /* 0x224 */ s16 smallFlameScroll;
    /* 0x226 */ s16 wallCheckTimer;
    /* 0x228 */ char unk_228[0x88];
    /* 0x2B0 */ f32 alpha;
    /* 0x2B4 */ char unk_2B4[0x8];
    /* 0x2BC */ ColliderCylinder collider;
} EnWizFire;

#define NA_SE_EV_ICE_MELT 0x10002F8
#define NA_SE_EV_BURN_OUT 0x10002B1 // SFX_FLAG folded in
#define NA_SE_EN_WIZ_EXP 0x1000513  // SFX_FLAG folded in
#define NA_SE_IT_SHIELD_REFLECT_MG 0x10001F3

#define EN_WIZ_FIRE_TYPE_MAGIC_PROJECTILE 0
#define EN_WIZ_FIRE_TYPE_ARCING_MAGIC_PROJECTILE 1
#define EN_WIZ_FIRE_TYPE_SMALL_FLAME 2
#define EN_WIZ_FIRE_TYPE_REFLECTED_MAGIC_PROJECTILE 3

#define EN_WIZ_FIRE_ACTION_POOL 2
#define EN_WIZ_FIRE_ACTION_KILL_MAGIC_PROJECTILE 3

#define ACTOR_EN_WIZ 0xF8 // mm's 0x15D

void EnWiz_SetupSmallFlame(EnWizFire* self, PlayState* play);     // 0x337978
void EnWiz_SmallFlame(EnWizFire* self, PlayState* play);          // 0x25160C
void EnWiz_MoveMagicProjectile(EnWizFire* self, PlayState* play); // 0x560C38
void EnWiz_KillMagicProjectile(EnWizFire* self, PlayState* play); // 0x24F53C
void EnWiz_Pool(EnWizFire* self, PlayState* play);                // 0x24CBC0

#ifdef __cplusplus
}
#endif

#endif
