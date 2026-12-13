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

#define BUBBLE_BODYPART_MAX 5
#define BB_BODY_PART_DRAW_STATUS_ALIVE 0
#define BB_BODY_PART_DRAW_STATUS_DEAD 1
#define NA_SE_EN_BUBLE_DOWN 0x1000535
#define NA_SE_EN_BUBLE_DEAD 0x1000536
#define BUBBLE_ANIM_FLYING ((struct AnimationHeader*)0) // mm's gBubbleFlyingAnim, an index
#define BUBBLE_ANIM_DAMAGE ((struct AnimationHeader*)2) // an index

// MM3D's offsets.
typedef struct EnBb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x2DC];
    /* 0x55C */ EnBbActionFunc actionFunc;
    /* 0x560 */ s8 bodyPartDrawStatus;
    /* 0x561 */ char unk_561[0x3];
    /* 0x564 */ s16 timer;
    /* 0x566 */ s16 attackWaitTimer; // Cannot start attacking the player if this is non-zero
    /* 0x568 */ s16 targetYRotation;
    /* 0x56A */ char unk_56A[0xE];
    /* 0x578 */ f32 flameScaleX;
    /* 0x57C */ f32 flameScaleY;
    /* 0x580 */ f32 drawDmgEffAlpha;
    /* 0x584 */ char unk_584[0x8];
    /* 0x58C */ Vec3f bodyPartsPos[5];
    /* 0x5C8 */ Vec3f bodyPartsVelocity[5];
    /* 0x604 */ ColliderSphere collider;
} EnBb;

void EnBb_SetupFlyIdle(EnBb* self);                   // 0x30349C
void EnBb_Down(EnBb* self, PlayState* play);          // 0x24C52C
void EnBb_Damage(EnBb* self, PlayState* play);        // 0x277870
void EnBb_Revive(EnBb* self, PlayState* play);        // 0x26FB50
void EnBb_WaitForRevive(EnBb* self, PlayState* play); // 0x379630
void EnBb_Dead(EnBb* self, PlayState* play);          // 0x553A6C
void EnBb_SetupDead(EnBb* self, PlayState* play);     // 0x2FAA74
void EnBb_Draw(Actor* thisx, PlayState* play);        // 0x353290

extern CollisionCheckInfoInit sEnBbColChkInfoInit; // 0x00670CB4

#ifdef __cplusplus
}
#endif

#endif
