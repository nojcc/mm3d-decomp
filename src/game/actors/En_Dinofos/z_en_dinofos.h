// The Dinolfos actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DINOFOS_H
#define MM3D_Z_EN_DINOFOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DINOFOS_COLLIDER_FIRE_START_INDEX 6

typedef enum EnDinofosBodyPart {
    /*  0 */ DINOFOS_BODYPART_LEFT_UPPER_LEG,
    /*  1 */ DINOFOS_BODYPART_LEFT_CLAWS,
    /*  2 */ DINOFOS_BODYPART_RIGHT_UPPER_LEG,
    /*  3 */ DINOFOS_BODYPART_RIGHT_CLAWS,
    /*  4 */ DINOFOS_BODYPART_UPPER_BODY,
    /*  5 */ DINOFOS_BODYPART_LEFT_FOREARM,
    /*  6 */ DINOFOS_BODYPART_LEFT_HAND,
    /*  7 */ DINOFOS_BODYPART_RIGHT_FOREARM,
    /*  8 */ DINOFOS_BODYPART_RIGHT_HAND,
    /*  9 */ DINOFOS_BODYPART_HEAD,
    /* 10 */ DINOFOS_BODYPART_JAW,
    /* 11 */ DINOFOS_BODYPART_LOWER_TAIL,
    /* 12 */ DINOFOS_BODYPART_MAX
} EnDinofosBodyPart;

struct EnDinofos;

typedef void (*EnDinofosActionFunc)(struct EnDinofos*, PlayState*);

typedef struct EnDinofos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ EnDinofosActionFunc actionFunc;
    /* 0xAA8 */ u8 envColorAlpha;
    /* 0xAA9 */ u8 eyeTexIndex;
    /* 0xAAA */ u8 drawDmgEffType;
    /* 0xAAB */ u8 isDodgingGoronPound;
    /* 0xAAC */ s16 targetRotY;
    /* 0xAAE */ s16 headRotY;
    /* 0xAB0 */ union { // multi-use timer
        s16 timer1;
        s16 cutsceneTimer;
        s16 attackTimer;
        s16 actionTimer;
        s16 stunTimer;
        s16 isJumpingBackward;
        s16 jumpType;
    };
    /* 0xAB2 */ union { // second multi-use timer
        s16 timer2;
        s16 idleTimer;
        s16 sidestepTimer;
        s16 walkTimer;
    };
    /* 0xAB4 */ char unk_AB4[0x4];
    /* 0xAB8 */ s16 subCamId;
    /* 0xABA */ Vec3s subCamRot;
    /* 0xAC0 */ s32 effectIndex;
    /* 0xAC4 */ f32 circlingRate;
    /* 0xAC8 */ f32 subCamAtStep;
    /* 0xACC */ f32 subCamEyeStep;
    /* 0xAD0 */ f32 drawDmgEffAlpha;
    /* 0xAD4 */ f32 drawDmgEffScale;
    /* 0xAD8 */ f32 drawDmgEffFrozenSteamScale;
    /* 0xADC */ Vec3f subCamEye;
    /* 0xAE8 */ Vec3f subCamAt;
    /* 0xAF4 */ Vec3f bodyPartsPos[DINOFOS_BODYPART_MAX];
    /* 0xB84 */ ColliderJntSph bodyAndFireCollider;
    /* 0xBA4 */ ColliderJntSphElement bodyAndFireColliderElements[9];
    /* 0xE74 */ ColliderQuad knifeCollider;
} EnDinofos;

#define NA_SE_EN_RIZA_CRY 0x1000491
#define NA_SE_EN_RIZA_WARAU 0x1000494 // MM3D's id
#define NA_SE_EN_RIZA_DEAD 0x1000495  // MM3D's id
#define NA_SE_EN_RIZA_JUMP 0x1000497

#define DINOFOS_JUMP_TYPE_FORWARD 0
#define DINOFOS_JUMP_TYPE_IN_PLACE 1
#define DINOFOS_JUMP_TYPE_BACKWARD 2
#define DINOFOS_JUMP_TYPE_SLASH 3
#define NA_SE_EN_RIZA_ATTACK 0x1000492
#define NA_SE_EN_RIZA_YELL 0x1000762   // MM3D's: EnDinofos_IntroCutsceneYell's, where mm plays NA_SE_EN_RIZA_ATTACK
#define NA_SE_EN_DODO_J_FIRE 0x100046A // MM3D's id, flag folded in

// mm's gDinolfosJumpAnim and gDinolfosAttackAnim, indices
#define EN_DINOFOS_ANIM_WALK ((struct AnimationHeader*)0) // mm's gDinolfosWalkAnim
#define EN_DINOFOS_ANIM_LAND ((struct AnimationHeader*)1) // mm's gDinolfosLandAnim
#define EN_DINOFOS_ANIM_JUMP ((struct AnimationHeader*)5)
#define EN_DINOFOS_ANIM_ATTACK ((struct AnimationHeader*)6)
#define EN_DINOFOS_ANIM_IDLE ((struct AnimationHeader*)7)       // mm's gDinolfosIdleAnim
#define EN_DINOFOS_ANIM_CRY ((struct AnimationHeader*)8)        // mm's gDinolfosCryAnim
#define EN_DINOFOS_ANIM_DIE ((struct AnimationHeader*)9)        // mm's gDinolfosDieAnim
#define EN_DINOFOS_ANIM_INTRO ((struct AnimationHeader*)10)     // mm's gDinolfosIntroAnim
#define EN_DINOFOS_ANIM_FIRE_START ((struct AnimationHeader*)2) // mm's gDinolfosFireStartAnim
#define EN_DINOFOS_ANIM_SIDESTEP ((struct AnimationHeader*)12)  // mm's gDinolfosSidestepAnim

void EnDinofos_Damaged(EnDinofos* self, PlayState* play);          // 0x2774C4
void EnDinofos_ChooseAction(EnDinofos* self, PlayState* play);     // 0x46B040
void EnDinofos_JumpSlash(EnDinofos* self, PlayState* play);        // 0x2A6B8C
void EnDinofos_SetupLand(EnDinofos* self);                         // 0x300434
void EnDinofos_StartBreatheFire(EnDinofos* self, PlayState* play); // 0x33704C
void EnDinofos_Land(EnDinofos* self, PlayState* play);             // 0x55C1E4

void EnDinofos_EndBreatheFire(EnDinofos* self, PlayState* play);                  // 0x2C2DF4
void EnDinofos_BreatheFire(EnDinofos* self, PlayState* play);                     // 0x5583D0
void EnDinofos_IntroCutsceneFall(EnDinofos* self, PlayState* play);               // 0x4441F8
void EnDinofos_IntroCutsceneBeforeFall(EnDinofos* self, PlayState* play);         // 0x444564
void EnDinofos_IntroCutsceneLandAndBreatheFire(EnDinofos* self, PlayState* play); // 0x44437C
void EnDinofos_SetupIdle(EnDinofos* self);                                        // 0x30AE60
void EnDinofos_Die(EnDinofos* self, PlayState* play);                             // 0x5538D8
void EnDinofos_PlayCutscene(EnDinofos* self, PlayState* play);                    // 0x3E5E04
void EnDinofos_Stunned(EnDinofos* self, PlayState* play);                         // 0x5648A0
s32 EnDinofos_Dodge(EnDinofos* self, PlayState* play);                            // 0x40FA80
void EnDinofos_Walk(EnDinofos* self, PlayState* play);                            // 0x55E32C
void EnDinofos_CircleAroundPlayer(EnDinofos* self, PlayState* play);              // 0x305A0C
void EnDinofos_DodgeProjectile(EnDinofos* self, PlayState* play);                 // 0x334E74
void EnDinofos_SetupCircleAroundPlayer(EnDinofos* self, PlayState* play);         // 0x414B7C
void EnDinofos_Jump(EnDinofos* self, PlayState* play);                            // 0x55A4F0
void EnDinofos_ChooseJump(EnDinofos* self, PlayState* play);                      // 0x337B04
void EnDinofos_Slash(EnDinofos* self, PlayState* play);                           // 0x27077C
void EnDinofos_TurnToPlayer(EnDinofos* self, PlayState* play);                    // 0x27ED8C
void EnDinofos_EnableBumperCollision(EnDinofos* self);                            // 0x4E6F74

static inline s32 EnDinofos_IsFacingPlayer(EnDinofos* self) {
    s16 angleToPlayer = self->actor.yawTowardsPlayer - (self->headRotY + self->actor.shape.rot.y);

    if (ABS_ALT(angleToPlayer) < 0x3000) {
        return true;
    }
    return false;
}

static inline void EnDinofos_SetupChooseJump(EnDinofos* self, s32 jumpType) {
    if (jumpType == DINOFOS_JUMP_TYPE_FORWARD) {
        FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_JUMP, 2.0f);
        EnDinofos_EnableBumperCollision(self);
    } else {
        FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_JUMP, -1.0f);
        if ((jumpType == DINOFOS_JUMP_TYPE_BACKWARD) || (jumpType == DINOFOS_JUMP_TYPE_SLASH)) {
            self->bodyAndFireCollider.base.acFlags &= ~AC_ON;
            EnDinofos_EnableBumperCollision(self);
        }
    }

    self->actor.speed = 0.0f;
    self->jumpType = jumpType;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnDinofos_ChooseJump;
}

#ifdef __cplusplus
}
#endif

#endif
