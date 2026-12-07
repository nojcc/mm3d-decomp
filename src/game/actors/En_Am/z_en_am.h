// The Armos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Am/z_en_am.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AM_H
#define MM3D_Z_EN_AM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAm;

typedef void (*EnAmActionFunc)(struct EnAm*, PlayState*);

typedef struct EnAm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x210];
    /* 0x490 */ SkelAnime skelAnime2; // MM3D's second skeleton, animated along with skelAnime
    /* 0x518 */ char unk_518[0x20C];
    /* 0x724 */ EnAmActionFunc actionFunc;
    /* 0x728 */ char unk_728[0x2];
    /* 0x72A */ s16 explodeTimer;
    /* 0x72C */ s16 returnHomeTimer; // counts down till the Armos returns to its spawn position
    /* 0x72E */ char unk_72E[0x2];
    /* 0x730 */ s16 armosYaw;
    /* 0x732 */ char unk_732[0x2];
    /* 0x734 */ f32 speed; // the Armos's hopping speed
    /* 0x738 */ char unk_738[0xA4];
    /* 0x7DC */ ColliderCylinder enemyCollider;
    /* 0x834 */ ColliderCylinder interactCollider;
} EnAm;

// MM3D's Animation_PlayLoopSetSpeed, with an animation index for the header.
void FUN_0051719c(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 playSpeed); // 0x51719C

#define ARMOS_ANIM_HOP ((struct AnimationHeader*)0) // mm's gArmosHopAnim

#define ARMOS_ANIM_PUSHED_BACK ((struct AnimationHeader*)1) // mm's gArmosPushedBackAnim

void func_808B0208(EnAm* self, PlayState* play); // 0x2BD6C0
void func_808AFF9C(EnAm* self);                  // 0x30B324
void func_808B0358(EnAm* self);                  // 0x30CB94
void func_808B04A8(EnAm* self, PlayState* play); // 0x3BC418
void func_808B066C(EnAm* self, PlayState* play); // 0x316D7C
void func_808B03C0(EnAm* self, PlayState* play); // 0x5737D0
void func_808B0894(EnAm* self, PlayState* play); // 0x54DA5C

void EnAm_RemoveEnemyTexture(EnAm* self, PlayState* play); // 0x56B1C4

#ifdef __cplusplus
}
#endif

#endif
