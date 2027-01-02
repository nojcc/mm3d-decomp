// Majora. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Boss_07/z_boss_07.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BOSS_07_H
#define MM3D_Z_BOSS_07_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAJORAS_INCARNATION_FOOT_MAX 2

typedef enum MajorasIncarnationDustSpawnPos {
    /* 0 */ MAJORAS_INCARNATION_DUST_SPAWN_POS_FEET,
    /* 1 */ MAJORAS_INCARNATION_DUST_SPAWN_POS_FOCUS
} MajorasIncarnationDustSpawnPos;

struct Boss07;

typedef struct MajoraWhip {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 gravity;
    /* 0x0C */ f32 mobility;
    /* 0x10 */ f32 deceleration;
    /* 0x14 */ f32 tension;
} MajoraWhip; // as far as the C reads it

typedef void (*Boss07ActionFunc)(struct Boss07*, PlayState*);

// mm's sub-actions of Boss07_Incarnation_Taunt (z_boss_07.c).
typedef enum MajorasIncarnationTauntSubAction {
    /* 0 */ MAJORAS_INCARNATION_TAUNT_SUB_ACTION_DANCE_1,
    /* 1 */ MAJORAS_INCARNATION_TAUNT_SUB_ACTION_DANCE_2,
    /* 2 */ MAJORAS_INCARNATION_TAUNT_SUB_ACTION_JUMP,
    /* 3 */ MAJORAS_INCARNATION_TAUNT_SUB_ACTION_MAX
} MajorasIncarnationTauntSubAction;

#define gMajorasWrathIdleAnim 23
#define gMajorasIncarnationFallOverLoopAnim 40
#define gMajorasMaskFloatingAnim 48
#define MAJORAS_MASK_EYE_DULL 1 // mm's
// mm's animations of Boss07_Wrath_SetupAttack, by index.
#define gMajorasWrathKickAnim 10
#define gMajorasWrathShortSingleWhipAttackAnim 15
#define gMajorasWrathWhipFlurryAttackAnim 16
#define gMajorasWrathDoubleWhipAttackAnim 17
#define gMajorasWrathLongSingleWhipAttackAnim 18
#define gMajorasWrathTauntAnim 19
#define gMajorasWrathThreeAttackComboAnim 20
#define gMajorasWrathSpinAttackAnim 22
// mm's sub-actions of Boss07_Wrath_Attack (z_boss_07.c).
typedef enum MajorasWrathAttackSubAction {
    /* 0 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_QUICK_WHIP,
    /* 1 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_FLURRY,
    /* 2 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_DOUBLE_WHIP,
    /* 3 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_LONG_WHIP,
    /* 4 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_SPIN_ATTACK,
    /* 5 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_TAUNT,
    /* 6 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_THREE_HIT,
    /* 7 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_WHIP_ATTACK_MAX,
    /* 7 */ MAJORAS_WRATH_ATTACK_SUB_ACTION_KICK = 7
} MajorasWrathAttackSubAction;

typedef struct Boss07 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ Boss07ActionFunc actionFunc;
    /* 0x01FC */ char unk_01FC[0x4];
    /* 0x0200 */ s16 frameCounter;
    /* 0x0202 */ u8 subAction; // mm's; FUN_003794b0 draws it at random
    /* 0x0203 */ char unk_0203[0x1];
    /* 0x0204 */ s16 timers[3];
    /* 0x020A */ char unk_020A[0x4];
    /* 0x020E */ s16 whipCollisionTimer; // mm's
    /* 0x0210 */ s16 damagedTimer;       // mm's
    /* 0x0212 */ char unk_0212[0x6];
    /* 0x0218 */ Vec3f targetPos;
    /* 0x0224 */ f32 speedToTarget;
    /* 0x0228 */ u8 canEvade;
    /* 0x0229 */ char unk_0229[0xB];
    /* 0x0234 */ s16 topPrecessionVelocity; // mm's: also Incarnation's target rotation while it dances
    /* 0x0236 */ char unk_0236[0x12];
    /* 0x0248 */ SkelAnime skelAnime;
    /* 0x02D4 */ f32 animEndFrame; // where FUN_00300dac ends the animation
    /* 0x02D8 */ char unk_02D8[0x2DEC];
    /* 0x30C4 */ f32 shockOrbScale;   // mm's
    /* 0x30C8 */ f32 shockSparkScale; // mm's
    /* 0x30CC */ char unk_30CC[0x518];
    /* 0x35E4 */ s32 whipShockMaxIndex; // mm's
    /* 0x35E8 */ char unk_35E8[0x4];
    /* 0x35EC */ MajoraWhip rightWhip; // which is which is by mm's order
    /* 0x3604 */ char unk_3604[0x7DC];
    /* 0x3DE0 */ s16 whipWrapStartIndex; // these two by their place: 0x18 before leftWhip, as in mm
    /* 0x3DE2 */ s16 whipWrapEndOffset;
    /* 0x3DE4 */ char unk_3DE4[0x14];
    /* 0x3DF8 */ MajoraWhip leftWhip;
    /* 0x3E10 */ char unk_3E10[0x185C];
    /* 0x566C */ Vec3f incarnationFeetPos[MAJORAS_INCARNATION_FOOT_MAX];
    /* 0x5684 */ char unk_5684[0x188];
    /* 0x580C */ f32 tentacleLengthScale;
    /* 0x5810 */ char unk_5810[0x10];
    /* 0x5820 */ s32 maskEyeTexIndex; // mm's; FUN_00302fac dulls it
    /* 0x5824 */ char unk_5824[0x4C];
    /* 0x5870 */ s16 angularVelocity;
    /* 0x5872 */ char unk_5872[0x4252];
    /* 0x9AC4 */ u32 cutsceneTimer; // mm's: also counts animation loops
} Boss07;                           // size = 0x9AC8 (at least)

// The Majora code's static variables, as far as the C reads them.
typedef struct Boss07Statics {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ Boss07* majorasWrath; // mm's sMajorasWrath
} Boss07Statics;

extern Boss07Statics D_0066009C;
extern Vec3f D_00774F0C;                               // mm's sMajoraSfxPos, by the call that takes it (0x54BB50)
void FUN_00334b18(Boss07* self, PlayState* play);      // 0x334B18, mm's Boss07_Incarnation_SetupRun
void FUN_0054bae0(Boss07* self, PlayState* play);      // 0x54BAE0, mm's Boss07_Incarnation_SquattingDance
void FUN_003794b0(Boss07* self, PlayState* play);      // 0x3794B0, mm's Boss07_Incarnation_SetupTaunt
void Boss07_Wrath_Idle(Boss07* self, PlayState* play); // 0x5733B4
void Boss07_Wrath_SetupIdle(Boss07* self, PlayState* play, s16 idleTimer);                            // 0x30C654
void Boss07_Incarnation_SpawnDust(Boss07* self, PlayState* play, u8 dustSpawnFrameMask, u8 spawnPos); // 0x2BF7B4

void FUN_00251d2c(Boss07* self, PlayState* play); // 0x251D2C, the action mm's Boss07_Wrath_SetupThrowTop sets
void FUN_00562158(Boss07* self, PlayState* play); // 0x562158, where mm sets Boss07_Wrath_Attack
void FUN_0055d5d8(Boss07* self, PlayState* play); // 0x55D5D8, the action mm's Boss07_Wrath_SetupTryGrab sets
void Boss07_Wrath_SetupAttack(Boss07* self, PlayState* play, s32 arg2); // 0x3046E8
void Boss07_Mask_SetupIdle(Boss07* self, PlayState* play);              // 0x3E8714
void FUN_002c5c54(Boss07* self, PlayState* play);                       // 0x2C5C54, mm's Boss07_Mask_Idle
void FUN_00302fac(Boss07* self, PlayState* play);                       // 0x302FAC, mm's Boss07_Mask_Stunned
void FUN_0037e0f8(Boss07* self, PlayState* play);                       // 0x37E0F8, mm's Boss07_Mask_Damaged
void Boss07_Mask_SetupDamaged(Boss07* self, PlayState* play, u8 damage, Actor* hitActor); // 0x46CBCC

// FUN_0026fa2c (0x26FA2C), mm's Boss07_Incarnation_Taunt, is declared in include/functions.h.
void FUN_0037dff0(Boss07* self, PlayState* play);                          // 0x37DFF0, mm's Boss07_Wrath_ShockStunned
void FUN_00538ed0(Boss07* self, PlayState* play, u8 canCancelCurrentJump); // 0x538ED0, mm's Boss07_Wrath_ChooseJump

void Boss07_Top_SetupMove(Boss07* self, PlayState* play); // 0x4144B8
void FUN_002ff938(Boss07* self, PlayState* play);         // 0x2FF938, the action mm's Boss07_Top_SetupMove sets

static inline void Boss07_SmoothStop(Boss07* self, f32 maxStep) {
    Math_ApproachZeroF(&self->actor.speed, 1.0f, maxStep);

    if (self->actor.bgCheckFlags & (BGCHECKFLAG_WALL | BGCHECKFLAG_CEILING)) {
        self->actor.speed = 0.0f;
    }
}

#ifdef __cplusplus
}
#endif

#endif
