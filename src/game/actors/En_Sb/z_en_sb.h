// The Shellblade. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sb/z_en_sb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SB_H
#define MM3D_Z_EN_SB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSb;

#define OBJECT_SB_LIMB_MAX 5

typedef void (*EnSbActionFunc)(struct EnSb*, PlayState*);

// MM3D's offsets.
typedef struct EnSb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ struct ZARInfo* zarInfo;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ SkelJoint jointTable[OBJECT_SB_LIMB_MAX];
    /* 0x38C */ SkelJoint morphTable[OBJECT_SB_LIMB_MAX];
    /* 0x490 */ char unk_490[0x4];
    /* 0x494 */ EnSbActionFunc actionFunc;
    /* 0x498 */ ColliderCylinder collider;
    /* 0x4F0 */ s16 fireCount; // mm's
    /* 0x4F2 */ s16 state;     // SHELLBLADE_*
    /* 0x4F4 */ s16 isDead;    // mm's
    /* 0x4F6 */ s16 attackTimer;
    /* 0x4F8 */ s16 vulnerableTimer;
    /* 0x4FA */ s16 yawAngle;
    /* 0x4FC */ s16 bounceCounter;
    /* 0x4FE */ u8 unk_4FE; // mm's unk_252
    /* 0x4FF */ char unk_4FF[0x5];
    /* 0x504 */ s16 unk_504;
} EnSb;

#define SHELLBLADE_OPEN 0
#define SHELLBLADE_WAIT_CLOSED 1
#define SHELLBLADE_WAIT_OPEN 2
#define SHELLBLADE_LUNGE 3
#define SHELLBLADE_BOUNCE 4

// The animations, by index: mm's object_sb_Anim_002C8C, object_sb_Anim_000194, object_sb_Anim_00004C,
// object_sb_Anim_000124 and object_sb_Anim_0000B4.
#define SB_ANIM_WAIT_OPEN ((struct AnimationHeader*)0)
#define SB_ANIM_OPEN ((struct AnimationHeader*)1)
#define SB_ANIM_WAIT_CLOSED ((struct AnimationHeader*)2)
#define SB_ANIM_LUNGE ((struct AnimationHeader*)3)
#define SB_ANIM_BOUNCE ((struct AnimationHeader*)4)

void EnSb_ReturnToIdle(EnSb* self, PlayState* play);                   // 0x2BA0D4
void EnSb_Open(EnSb* self, PlayState* play);                           // 0x51E1D8
void EnSb_Bounce(EnSb* self, PlayState* play);                         // 0x26A3C8
void EnSb_Idle(EnSb* self, PlayState* play);                           // 0x51E2B4
void EnSb_Lunge(EnSb* self, PlayState* play);                          // 0x26A2F8
void EnSb_WaitOpen(EnSb* self, PlayState* play);                       // 0x2BA04C
void EnSb_TurnAround(EnSb* self, PlayState* play);                     // 0x548244
void EnSb_SetupWaitClosed(EnSb* self);                                 // 0x265848
void EnSb_SetupLunge(EnSb* self);                                      // 0x31A2F8
extern Vec3f D_00682B38[];                                             // 0x00682B38, mm's sFlamePosOffsets
void FUN_002e7d84(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2E7D84
void FUN_002e7d5c(Actor* thisx, PlayState* play);                      // 0x2E7D5C, mm's EnSb_Destroy

static inline void EnSb_SpawnBubbles(PlayState* play, EnSb* self) {
    s32 bubbleCount;

    if (self->actor.depthInWater > 0.0f) {
        for (bubbleCount = 0; bubbleCount < 10; bubbleCount++) {
            EffectSsBubble_Spawn(play, &self->actor.world.pos, 10.0f, 10.0f, 30.0f, 0.25f);
        }
    }
}

#ifdef __cplusplus
}
#endif

#endif
