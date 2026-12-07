// The Big Poe actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BIGPO_H
#define MM3D_Z_EN_BIGPO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBigpo;

typedef void (*EnBigpoActionFunc)(struct EnBigpo*, PlayState*);

typedef enum EnBigpoType {
    /* 3 */ BIG_POE_TYPE_CHOSEN_FIRE = 3,
    /* 4 */ BIG_POE_TYPE_REVEALED_FIRE = 4,
    /* 5 */ BIG_POE_TYPE_UNK5 = 5
} EnBigpoType;

#define EN_BIGPO_ANIM_FLOAT ((struct AnimationHeader*)3) // mm's gBigPoeFloatAnim, an index

typedef struct EnBigpo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x18];
    /* 0x298 */ Color_RGBA8 mainColor;
    /* 0x29C */ char unk_29C[0x530];
    /* 0x7CC */ EnBigpoActionFunc actionFunc;
    /* 0x7D0 */ char unk_7D0[0x2];
    /* 0x7D2 */ s16 idleTimer;
    /* 0x7D4 */ s16 unk208;
    /* 0x7D6 */ s16 angularVelocity;
    /* 0x7D8 */ char unk_7D8[0x6];
    /* 0x7DE */ s16 hoverHeightCycleTimer;
    /* 0x7E0 */ char unk_7E0[0x4];
    /* 0x7E4 */ f32 savedHeight;
    /* 0x7E8 */ char unk_7E8[0xBC];
    /* 0x8A4 */ ColliderCylinder collider;
} EnBigpo;

void EnBigpo_RevealedFire(Actor* thisx, PlayState* play);         // 0x500F4C
void EnBigpo_RevealedFireGrowing(EnBigpo* self, PlayState* play); // 0x4AEF04

void EnBigpo_AdjustPoAlpha(EnBigpo* self, s32 alphaDiff);         // 0x2AF040
void EnBigpo_SetupIdleFlying(EnBigpo* self);                      // 0x2C2EF8
void EnBigpo_IdleFlying(EnBigpo* self, PlayState* play);          // 0x53B8C8
void EnBigpo_SpinningUp(EnBigpo* self, PlayState* play);          // 0x3BAC3C
void EnBigpo_SpinAttack(EnBigpo* self, PlayState* play);          // 0x271E98
void EnBigpo_SpinningDown(EnBigpo* self, PlayState* play);        // 0x334D88
void EnBigpo_WarpingOut(EnBigpo* self, PlayState* play);          // 0x2FA160
void EnBigpo_BurnAwayDeath(EnBigpo* self, PlayState* play);       // 0x54ECA0
void EnBigpo_ScoopSoulIdle(EnBigpo* self, PlayState* play);       // 0x56442C
void EnBigpo_ScoopSoulFadingAway(EnBigpo* self, PlayState* play); // 0x38003C
void EnBigpo_CheckHealth(EnBigpo* self, PlayState* play);         // 0x2786B8
void EnBigpo_RevealedFireIdle(EnBigpo* self, PlayState* play);    // 0x4EEC94
void EnBigpo_WaitingForDampe(EnBigpo* self, PlayState* play);     // 0x46D0C0
void EnBigpo_WaitCutsceneQueue(EnBigpo* self, PlayState* play);   // 0x3E620C

#ifdef __cplusplus
}
#endif

#endif
