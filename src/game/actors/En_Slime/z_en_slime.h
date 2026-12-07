// The Chuchu. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Slime/z_en_slime.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SLIME_H
#define MM3D_Z_EN_SLIME_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSlime;

typedef void (*EnSlimeActionFunc)(struct EnSlime*, PlayState*);

typedef struct EnSlime {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnSlimeActionFunc actionFunc;
    /* 0x1FC */ u8 iceBlockTimer;
    /* 0x1FD */ u8 eyeTexIndex;
    /* 0x1FE */ char unk_1FE[0x2];
    /* 0x200 */ s16 timer;
    /* 0x202 */ s16 idleRotY;
    /* 0x204 */ char unk_204[0x4];
    /* 0x208 */ Vec3f wobbleRot;
    /* 0x214 */ char unk_214[0x5C];
    /* 0x270 */ ColliderCylinder collider;
} EnSlime;

#define ICE_BLOCK_UNUSED 0xFF

#define EN_SLIME_EYETEX_OPEN 0
#define EN_SLIME_EYETEX_HALF 1
#define EN_SLIME_EYETEX_MAX 4

#define NA_SE_EN_SLIME_DAMAGE 0x1000522 // MM3D's id
#define NA_SE_EN_SLIME_DEAD 0x1000526   // MM3D's id

extern Vec3f sEnSlimeBubbleAccel; // 0x0079B808, mm's sBubbleAccel

void EnSlime_Damaged(EnSlime* self, PlayState* play);                // 0x2789B4
void EnSlime_SetupDamaged(EnSlime* self, PlayState* play, s32 arg2); // 0x37B344
void EnSlime_Idle(EnSlime* self, PlayState* play);                   // 0x56CDD4
void EnSlime_TurnToPlayer(EnSlime* self, PlayState* play);           // 0x337CE0
void EnSlime_MoveInDirection(EnSlime* self, PlayState* play);        // 0x55F398

#ifdef __cplusplus
}
#endif

#endif
