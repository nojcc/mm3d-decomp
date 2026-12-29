// Blue Bubble. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bb/z_en_bb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BB_H
#define MM3D_Z_EN_BB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBb;

typedef void (*EnBbActionFunc)(struct EnBb*, PlayState*);

#define BB_BODY_PART_DRAW_STATUS_ALIVE 0
#define BB_BODY_PART_DRAW_STATUS_DEAD 1
#define NA_SE_EN_BUBLE_DEAD 0x1000536

#define EN_BB_ATTACK_RANGE(thisx) (((thisx)->params >> 8) & 0xFF)

// MM3D's offsets.
typedef struct EnBb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[7];
    /* 0x3F0 */ SkelJoint morphTable[7];
    /* 0x55C */ EnBbActionFunc actionFunc;
    /* 0x560 */ s8 bodyPartDrawStatus;
    /* 0x561 */ char unk_561[0x3];
    /* 0x564 */ s16 timer;
    /* 0x566 */ s16 attackWaitTimer; // Cannot start attacking the player if this is non-zero
    /* 0x568 */ s16 targetYRotation;
    /* 0x56A */ s16 bobPhase;
    /* 0x56C */ f32 maxSpeed;
    /* 0x570 */ f32 flyHeightMod;
    /* 0x574 */ f32 attackRange;
    /* 0x578 */ f32 flameScaleX;
    /* 0x57C */ f32 flameScaleY;
    /* 0x580 */ f32 drawDmgEffAlpha;
    /* 0x584 */ char unk_584[0x8];
    /* 0x58C */ Vec3f bodyPartsPos[5];
    /* 0x5C8 */ Vec3f bodyPartsVelocity[5];
    /* 0x604 */ ColliderSphere collider;
    /* 0x66C */ struct ModelPair* pair; // MM3D's
    /* 0x670 */ void* models[4];        // MM3D's
} EnBb;

void EnBb_SetupFlyIdle(EnBb* self);                   // 0x30349C
void EnBb_FlyIdle(EnBb* self, PlayState* play);       // 0x55E470
void EnBb_Attack(EnBb* self, PlayState* play);        // 0x2708D0
void EnBb_Down(EnBb* self, PlayState* play);          // 0x24C52C
void EnBb_Damage(EnBb* self, PlayState* play);        // 0x277870
void EnBb_Revive(EnBb* self, PlayState* play);        // 0x26FB50
void EnBb_WaitForRevive(EnBb* self, PlayState* play); // 0x379630
void EnBb_Dead(EnBb* self, PlayState* play);          // 0x553A6C
void EnBb_SetupDead(EnBb* self, PlayState* play);     // 0x2FAA74
void FUN_003bb468(EnBb* self, PlayState* play);       // 0x3BB468 (MM3D only; EnBb_FlyIdle goes to it)
void EnBb_Draw(Actor* thisx, PlayState* play);        // 0x353290

extern CollisionCheckInfoInit sEnBbColChkInfoInit; // 0x00670CB4

static inline void EnBb_CheckForWall(EnBb* self) {
    s16 yawDiff;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        yawDiff = self->actor.shape.rot.y - self->actor.wallYaw;
        if (ABS_ALT(yawDiff) > 0x4000) {
            self->actor.shape.rot.y = ((self->actor.wallYaw * 2) - self->actor.shape.rot.y) - 0x8000;
        }

        self->targetYRotation = self->actor.shape.rot.y;
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WALL;
    }
}

#ifdef __cplusplus
}
#endif

#endif
