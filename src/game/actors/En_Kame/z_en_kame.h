// The Snapper. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Kame/z_en_kame.h, as far as
// it is used.
#ifndef MM3D_Z_EN_KAME_H
#define MM3D_Z_EN_KAME_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKame;

typedef void (*EnKameActionFunc)(struct EnKame*, PlayState*);

// MM3D's animation indices for the Snapper's skeleton, where mm passes the animation itself.
#define ENKAME_ANIM_DEATH 3
#define ENKAME_ANIM_RETREAT_INTO_SHELL ((struct AnimationHeader*)5)
#define ENKAME_ANIM_EMERGE_FROM_SHELL ((struct AnimationHeader*)9)
#define ENKAME_ANIM_FLIP_UPRIGHT ((struct AnimationHeader*)6) // mm's gSnapperFlipUprightAnim
#define ENKAME_ANIM_WIGGLE_LEGS ((struct AnimationHeader*)7)  // mm's gSnapperWiggleLegsAnim
#define ENKAME_ANIM_FAIL_TO_FLIP ((struct AnimationHeader*)8) // mm's gSnapperFailToFlipUprightAnim

// EnKame.eyeIndex (mm's, in z_en_kame.c).
#define EN_KAME_EYE_OPEN 0
#define EN_KAME_EYE_HALF_CLOSING 1
#define EN_KAME_EYE_CLOSED 2
#define EN_KAME_EYE_HALF_OPENING 3
#define EN_KAME_EYE_MAX 4
#define ENKAME_ANIM_WALK ((struct AnimationHeader*)0)  // mm's gSnapperWalkAnim, an index
#define ENKAME_ANIM_IDLE ((struct AnimationHeader*)12) // mm's gSnapperIdleAnim, an index

typedef struct EnKame {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime snapperSkelAnime;
    /* 0x284 */ char unk_284[0x478];
    /* 0x6FC */ SkelAnime spikedSnapperSkelAnime;
    /* 0x788 */ char unk_788[0x328];
    /* 0xAB0 */ FaceAnimations faceAnims;
    /* 0xCA0 */ EnKameActionFunc actionFunc;
    /* 0xCA4 */ u8 eyeIndex;
    /* 0xCA5 */ u8 drawDmgEffType;
    /* 0xCA6 */ union {
        s16 timer;
        s16 targetAngularVelocityY;
        s16 flipType;
    };
    /* 0xCA8 */ s16 voiceTimer;
    /* 0xCAA */ s16 stunTimer;
    /* 0xCAC */ s16 targetRotY;
    /* 0xCAE */ s16 angularVelocityY;
    /* 0xCB0 */ f32 limbScaleXZ;
    /* 0xCB4 */ union {
        f32 limbScaleY;  // used the Snapper's regular form (i.e., when it's walking around on its legs)
        f32 spikesScale; // used for the Snapper's "spiked" form
    };
    /* 0xCB8 */ f32 drawDmgEffAlpha;
    /* 0xCBC */ f32 drawDmgEffScale;
    /* 0xCC0 */ f32 drawDmgEffFrozenSteamScale;
    /* 0xCC4 */ Vec3f targetPos;
    /* 0xCD0 */ Vec3f bodyPartsPos[10];
    /* 0xD48 */ ColliderCylinder collider;
} EnKame;

void EnKame_Damaged(EnKame* self, PlayState* play);                        // 0x278458
void EnKame_Draw(Actor* thisx, PlayState* play);                           // 0x3D0D3C
s32 FUN_002c1388(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2C1388: mm's EnKame_OverrideLimbDraw
void EnKame_DrawSpikedSnapper(Actor* thisx, PlayState* play);              // 0x4CB1B0
void EnKame_Dead(EnKame* self, PlayState* play);                           // 0x54E850
void EnKame_SetupDead(EnKame* self, PlayState* play);                      // 0x2F93C8
void EnKame_Walk(EnKame* self, PlayState* play);                           // 0x55F1E4
void EnKame_PrepareToAttack(EnKame* self, PlayState* play);                // 0x3BAA94
void EnKame_SetupWalk(EnKame* self);                                       // 0x303B94
void EnKame_SetupPrepareToAttack(EnKame* self);                            // 0x48FE70
void EnKame_UpdateDamage(EnKame* self, PlayState* play);                   // 0x3FD36C
void EnKame_Idle(EnKame* self, PlayState* play);                           // 0x56C150
void EnKame_SetupIdle(EnKame* self);                                       // 0x30B6EC
void EnKame_RetreatIntoShell(EnKame* self, PlayState* play);               // 0x2A5CB4
void EnKame_Attack(EnKame* self, PlayState* play);                         // 0x271CA4
void EnKame_EmergeFromShell(EnKame* self, PlayState* play);                // 0x2C31C0
void EnKame_Struggle(EnKame* self, PlayState* play);                       // 0x2C8604
void EnKame_Stunned(EnKame* self, PlayState* play);                        // 0x564E84
void EnKame_Flip(EnKame* self, PlayState* play);                           // 0x2A833C
void EnKame_FlipUpright(EnKame* self, PlayState* play);                    // 0x27E49C
void EnKame_ProcessAttackEffects(EnKame* self, PlayState* play);           // 0x48EB88
void EnKame_BurstIntoFlames(EnKame* self, PlayState* play);                // 0x250A08

static inline void EnKame_SetupStruggle(EnKame* self) {
    FUN_00515538(&self->snapperSkelAnime, ENKAME_ANIM_WIGGLE_LEGS, -3.0f);
    self->actor.speed = 0.0f;
    self->collider.base.acFlags |= AC_ON;
    self->collider.base.acFlags &= ~AC_HARD;
    self->collider.base.colMaterial = COL_MATERIAL_HIT6;
    self->actionFunc = EnKame_Struggle;
}

static inline void EnKame_SetAttackSpeed(EnKame* self) {
    self->actor.speed = self->angularVelocityY * (5.0f / 0x1D80);
    self->actor.shape.rot.z = self->angularVelocityY * (13.0f / 118.0f);
}

#ifdef __cplusplus
}
#endif

#endif
