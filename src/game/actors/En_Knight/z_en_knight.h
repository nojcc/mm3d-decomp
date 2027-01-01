// Igos du Ikana and his lackeys. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Knight/z_en_knight.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KNIGHT_H
#define MM3D_Z_EN_KNIGHT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKnight;

typedef void (*EnKnightActionFunc)(struct EnKnight*, PlayState*);

typedef struct EnKnight {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u16 curtainsLightRayAngle;
    /* 0x1FA */ s16 randTimer;
    /* 0x1FC */ s16 timers[3];
    /* 0x202 */ u8 subAction; // after timers, where mm has it before them
    /* 0x203 */ char unk_203[0x1];
    /* 0x204 */ u8 inCurtainCutscene;
    /* 0x205 */ char unk_205[0x1];
    /* 0x206 */ u8 closeCurtainAction;
    /* 0x207 */ char unk_207[0x1];
    /* 0x208 */ s16 invincibilityTimer;
    /* 0x20A */ char unk_20A[0x2];
    /* 0x20C */ s16 strafeTarget;
    /* 0x20E */ s16 strafeMaxStep;
    /* 0x210 */ char unk_210[0x12];
    /* 0x222 */ s16 yawToPlayer;
    /* 0x224 */ char unk_224[0x8];
    /* 0x22C */ f32 bodyAlpha;
    /* 0x230 */ f32 shadowAlphaFactor; // mm's
    /* 0x234 */ s16 neckYaw;
    /* 0x236 */ s16 neckYawTarget;
    /* 0x238 */ s16 neckRoll;
    /* 0x23A */ s16 neckRollTarget;
    /* 0x23C */ s16 neckRotationMaxStep;
    /* 0x23E */ s16 neckRotationStepScale;
    /* 0x240 */ u8 swordColliderActive;
    /* 0x241 */ char unk_241[0x1];
    /* 0x242 */ u8 canRetreat;
    /* 0x243 */ char unk_243[0x1];
    /* 0x244 */ SkelAnime skelAnime;
    /* 0x2D0 */ f32 animEndFrame;
    /* 0x2D4 */ char unk_2D4[0xB4];
    /* 0x388 */ u8 isHeadless;
    /* 0x389 */ u8 igosCurtainReaction;
    /* 0x38A */ u8 lightRayDamageTimer;
    /* 0x38B */ u8 retreatWhileShielding;
    /* 0x38C */ char unk_38C[0xD];
    /* 0x399 */ u8 drawDmgEffState;
    /* 0x39A */ char unk_39A[0x2];
    /* 0x39C */ f32 animMovementX;
    /* 0x3A0 */ f32 animMovementZ;
    /* 0x3A4 */ Vec3f feetPositions[2];
    /* 0x3BC */ SkelJoint jointTable[32];
    /* 0xA3C */ SkelJoint morphTable[32];
    /* 0x10BC */ EnKnightActionFunc actionFunc;
    /* 0x10C0 */ char unk_10C0[0x4];
    /* 0x10C4 */ u8 unk_10C4; // MM3D's: chooses between two sets of animations
    /* 0x10C5 */ char unk_10C5[0x17];
    /* 0x10DC */ Vec3f retreatTowards;
    /* 0x10E8 */ char unk_10E8[0x4];
    /* 0x10EC */ f32 blureAlpha;
    /* 0x10F0 */ Vec3f blureTranslation;
    /* 0x10FC */ Vec3f blureRotation;
    /* 0x1108 */ char unk_1108[0x8];
    /* 0x1110 */ f32 shieldLightReflectionScale;
    /* 0x1114 */ char unk_1114[0x148];
    /* 0x125C */ ColliderJntSph bodyCollider;
    /* 0x127C */ char unk_127C[0x148];
    /* 0x13C4 */ u8 inCurtainReaction;
    /* 0x13C5 */ char unk_13C5[0x9];
    /* 0x13CE */ s16 subCamId;
    /* 0x13D0 */ char unk_13D0[0x24];
    /* 0x13F4 */ u32 walkSfx;
    /* 0x13F8 */ u32 pauseSfx;
    /* 0x13FC */ char unk_13FC[0x8];
    /* 0x1404 */ u32 attackSfx;
} EnKnight;

// mm's EnKnightParam (z_en_knight.h).
typedef enum {
    /*   0 */ EN_KNIGHT_PARAM_IGOS_MAIN = 0,
    /*  35 */ EN_KNIGHT_PARAM_OTHERS = 35,
    /* 100 */ EN_KNIGHT_PARAM_IGOS_HEAD = 100,
    /* 200 */ EN_KNIGHT_PARAM_KNIGHT_BODY_AFTERIMAGE = 200,
    /* 201 */ EN_KNIGHT_PARAM_IGOS_BODY_AFTERIMAGE,
    /* 202 */ EN_KNIGHT_PARAM_IGOS_HEAD_AFTERIMAGE
} EnKnightParam;

// mm's KnightCloseCurtainAction (z_en_knight.h).
#define KNIGHT_CLOSE_CURTAIN_ACTION_0 0
#define KNIGHT_CLOSE_CURTAIN_ACTION_1 1
#define KNIGHT_CLOSE_CURTAIN_ACTION_2 2

// mm's sub-actions of EnKnight_FlyingHeadDone.
#define KNIGHT_SUB_ACTION_FLYING_HEAD_DONE_0 0
#define KNIGHT_SUB_ACTION_FLYING_HEAD_DONE_1 1
#define KNIGHT_SUB_ACTION_FLYING_HEAD_DONE_2 2

// mm's sub-actions of EnKnight_BreathAttack (z_en_knight.c).
#define KNIGHT_SUB_ACTION_BREATH_ATTACK_0 0
#define KNIGHT_SUB_ACTION_BREATH_ATTACK_1 1
#define KNIGHT_SUB_ACTION_BREATH_ATTACK_2 2

// mm's sub-actions of EnKnight_IgosReactToCurtains (z_en_knight.h).
#define KNIGHT_SUB_ACTION_CURTAIN_REACT_WAIT 0
#define KNIGHT_SUB_ACTION_CURTAIN_REACT_BEGIN 1
#define KNIGHT_SUB_ACTION_CURTAIN_REACT_PERFORM 2

// mm's sub-actions of EnKnight_Retreat (z_en_knight.c).
#define KNIGHT_SUB_ACTION_RETREAT_0 0
#define KNIGHT_SUB_ACTION_RETREAT_1 1
#define KNIGHT_SUB_ACTION_RETREAT_2 2
#define KNIGHT_SUB_ACTION_RETREAT_3 3

// The first of mm's sub-actions of EnKnight_IgosSitting and of EnKnight_CaptainsHatCS (z_en_knight.c).
#define KNIGHT_SUB_ACTION_IGOS_SITTING_0 0
#define KNIGHT_SUB_ACTION_CAPTAINS_HAT_CS_IGOS_SITTING 0

// mm's gKnightIgosBreathAttackAnim and gKnightIgosBreathAttackStopAnim, as indices, and the same in the set unk_10C4
// chooses.
#define KNIGHT_ANIM_IGOS_BREATH_ATTACK 74
#define KNIGHT_ANIM_IGOS_BREATH_ATTACK_STOP 88
#define KNIGHT_ANIM_IGOS_BREATH_ATTACK_10C4 19
#define KNIGHT_ANIM_IGOS_BREATH_ATTACK_STOP_10C4 33

// mm's gKnightSlowWalkShieldingAnim, as an index, and the same in the set unk_10C4 chooses.
#define KNIGHT_ANIM_SLOW_WALK_SHIELDING 64
#define KNIGHT_ANIM_SLOW_WALK_SHIELDING_10C4 9

// mm's gKnightIdleAnim, as an index, and the same in the set unk_10C4 chooses.
#define KNIGHT_ANIM_IDLE 63
#define KNIGHT_ANIM_IDLE_10C4 8

void EnKnight_Retreat(EnKnight* self, PlayState* play);                             // 0x54BDCC
void EnKnight_Strafe(EnKnight* self, PlayState* play);                              // 0x56A8AC
void EnKnight_Dead(EnKnight* self, PlayState* play);                                // 0x2509C8
void EnKnight_BreathAttack(EnKnight* self, PlayState* play);                        // 0x37D9E4
void EnKnight_SpawnBreathEffects(EnKnight* self, PlayState* play, s16 pitchOffset); // 0x2F4E10
void EnKnight_SetupWait(EnKnight* self, PlayState* play);                           // 0x30ADE0
void EnKnight_LowSwingEnd(EnKnight* self, PlayState* play);                         // 0x3BA8A4
void EnKnight_Wait(EnKnight* self, PlayState* play);                                // 0x56ADF0
void EnKnight_TurnToPlayer(EnKnight* self, PlayState* play);                        // 0x33B4D4
void EnKnight_ApproachPlayer(EnKnight* self, PlayState* play);                      // 0x53F638
void EnKnight_SpawnDustAtFeet(EnKnight* self, PlayState* play, u8 timerMask);       // 0x537EE8
void EnKnight_SetupJumpAttack(EnKnight* self, PlayState* play);                     // 0x414384
void EnKnight_JumpAttack(EnKnight* self, PlayState* play);                          // 0x2FE358
void EnKnight_FlyingHeadDone(EnKnight* self, PlayState* play);                      // 0x37DC58
void EnKnight_IgosReactToCurtains(EnKnight* self, PlayState* play);                 // 0x27CC30
void EnKnight_KnightCaptainsHatCS(EnKnight* self, PlayState* play);                 // 0x2C620C
void FUN_002c4c88(EnKnight* self, PlayState* play); // 0x2C4C88, where mm sets EnKnight_IgosSitting
void FUN_002fe488(EnKnight* self, PlayState* play); // 0x2FE488, where mm has EnKnight_CaptainsHatCS

#ifdef __cplusplus
}
#endif

#endif
