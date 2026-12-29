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

#define EN_SLIME_BODYPART_MAX 5

typedef struct EnSlime {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnSlimeActionFunc actionFunc;
    /* 0x1FC */ u8 iceBlockTimer;
    /* 0x1FD */ u8 eyeTexIndex;
    /* 0x1FE */ u8 drawDmgEffType;
    /* 0x1FF */ char unk_1FF[0x1];
    /* 0x200 */ s16 timer;
    /* 0x202 */ s16 idleRotY;
    /* 0x204 */ char unk_204[0x2];
    /* 0x206 */ s16 reviveTime;
    /* 0x208 */ Vec3f wobbleRot;
    /* 0x214 */ char unk_214[0x4];
    /* 0x218 */ f32 drawDmgEffAlpha;
    /* 0x21C */ char unk_21C[0x8];
    /* 0x224 */ f32 distLimit;
    /* 0x228 */ char unk_228[0xC];
    /* 0x234 */ Vec3f bodyPartsPos[EN_SLIME_BODYPART_MAX];
    /* 0x270 */ ColliderCylinder collider;
    /* 0x2C8 */ char unk_2C8[0xC];
    /* 0x2D4 */ void* unk_2D4; // MM3D's; EnSlime_Dead passes it to FUN_005dfd80 when set
} EnSlime;

typedef enum EnSlimeType {
    /* 0 */ EN_SLIME_TYPE_BLUE,
    /* 1 */ EN_SLIME_TYPE_GREEN,
    /* 2 */ EN_SLIME_TYPE_YELLOW,
    /* 3 */ EN_SLIME_TYPE_RED,
    /* 4 */ EN_SLIME_TYPE_MAX
} EnSlimeType;

#define ICE_BLOCK_UNUSED 0xFF

#define EN_SLIME_EYETEX_OPEN 0
#define EN_SLIME_EYETEX_HALF 1
#define EN_SLIME_EYETEX_MAX 4

#define NA_SE_EN_SLIME_JUMP 0x1000521   // MM3D's id
#define NA_SE_EN_SLIME_DAMAGE 0x1000522 // MM3D's id

extern Vec3f sEnSlimeBubbleAccel; // 0x0079B808, mm's sBubbleAccel

void EnSlime_Damaged(EnSlime* self, PlayState* play);                // 0x2789B4
void EnSlime_SetupDamaged(EnSlime* self, PlayState* play, s32 arg2); // 0x37B344
void EnSlime_Idle(EnSlime* self, PlayState* play);                   // 0x56CDD4
void EnSlime_TurnToPlayer(EnSlime* self, PlayState* play);           // 0x337CE0
void EnSlime_MoveInDirection(EnSlime* self, PlayState* play);        // 0x55F398
void EnSlime_SetupIdle(EnSlime* self);                               // 0x30B950
void EnSlime_SetupTurnToPlayer(EnSlime* self);                       // 0x443D44
void EnSlime_MoveToHome(EnSlime* self, PlayState* play);             // 0x27E5B0
void EnSlime_Jump(EnSlime* self, PlayState* play);                   // 0x55A7B8
void EnSlime_Land(EnSlime* self, PlayState* play);                   // 0x55C454
void EnSlime_ReactToBluntHit(EnSlime* self, PlayState* play);        // 0x2A7E98
void EnSlime_Dead(EnSlime* self, PlayState* play);                   // 0x54F454
void EnSlime_WaitForRevive(EnSlime* self, PlayState* play);          // 0x3BD03C
void EnSlime_Draw(Actor* thisx, PlayState* play);                    // 0x401998
void EnSlime_Revive(EnSlime* self, PlayState* play);                 // 0x2A8674
void EnSlime_Stun(EnSlime* self, PlayState* play);                   // 0x565308
void EnSlime_IceBlock(EnSlime* self, PlayState* play);               // 0x53EB30
void EnSlime_SpawnIceBlock(EnSlime* self, PlayState* play);          // 0x2FDCD0

static inline void EnSlime_Blink(EnSlime* self) {
    if (self->eyeTexIndex != EN_SLIME_EYETEX_OPEN) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex == EN_SLIME_EYETEX_MAX) {
            self->eyeTexIndex = EN_SLIME_EYETEX_OPEN;
        }
    } else if (Rand_ZeroOne() < 0.05f) {
        self->eyeTexIndex = EN_SLIME_EYETEX_HALF;
    }
}

static inline void EnSlime_SetupMoveToHome(EnSlime* self) {
    self->timer = 36;
    self->idleRotY = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnSlime_MoveToHome;
}

#ifdef __cplusplus
}
#endif

#endif
