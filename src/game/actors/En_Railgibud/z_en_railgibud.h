// The Music Box House's patrolling Gibdos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAILGIBUD_H
#define MM3D_Z_EN_RAILGIBUD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRailgibud;

#define GIBDO_LIMB_MAX 17
#define EN_RAILGIBUD_TYPE_GIBDO 0
#define EN_RAILGIBUD_TYPE_REDEAD 1

typedef void (*EnRailgibudActionFunc)(struct EnRailgibud*, PlayState*);

// MM3D's offsets.
typedef struct EnRailgibud {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnRailgibudActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0xBC];
    /* 0x39C */ Vec3s* pathPoints;
    /* 0x3A0 */ s32 currentPoint;
    /* 0x3A4 */ s32 pathCount;
    /* 0x3A8 */ char unk_3A8[0x8];
    /* 0x3B0 */ SkelJoint jointTable[GIBDO_LIMB_MAX];
    /* 0x724 */ SkelJoint morphTable[GIBDO_LIMB_MAX];
    /* 0xA98 */ Vec3s headRot;
    /* 0xA9E */ Vec3s torsoRot;
    /* 0xAA4 */ s16 shouldWalkForward; // only used by the "main" Gibdo
    /* 0xAA6 */ char unk_AA6[0x2];
    /* 0xAA8 */ s16 grabState; // mm's name
    /* 0xAAA */ union {
        s16 headShakeTimer;  // mm's name
        s16 grabDamageTimer; // mm's name
    };
    /* 0xAAC */ s16 grabWaitTimer; // mm's name
    /* 0xAAE */ s16 drawDmgEffTimer;
    /* 0xAB0 */ s16 type;
    /* 0xAB2 */ char unk_AB2[0x2];
    /* 0xAB4 */ s32 unk_AB4; // MM3D's: whether it is in position to attack
    /* 0xAB8 */ f32 unk_AB8; // MM3D's: its distance behind the player while grabbing
    /* 0xABC */ char unk_ABC[0xC];
    /* 0xAC8 */ u8 drawDmgEffType;
    /* 0xAC9 */ s8 unk_405; // mm's name, after its offset there
} EnRailgibud;

#define EN_RAILGIBUD_GRAB_START 0
#define EN_RAILGIBUD_GRAB_ATTACK 1
#define EN_RAILGIBUD_GRAB_RELEASE 2
#define EN_RAILGIBUD_ANIM_GRAB_ATTACK 0
#define EN_RAILGIBUD_ANIM_GRAB_END 1
#define EN_RAILGIBUD_ANIM_IDLE 9
#define EN_RAILGIBUD_ANIM_WALK 10

extern AnimationInfo sEnRailgibudAnimationInfo[]; // 0x00681F94, mm's sAnimationInfo

void EnRailgibud_TurnAwayAndShakeHead(EnRailgibud* self, PlayState* play); // 0x3A5148
void EnRailgibud_Damage(EnRailgibud* self, PlayState* play);               // 0x401258
void EnRailgibud_WalkToHome(EnRailgibud* self, PlayState* play);           // 0x430DC0
void EnRailgibud_AttemptPlayerFreeze(EnRailgibud* self, PlayState* play);  // 0x3A4F68
void EnRailgibud_WalkInCircles(EnRailgibud* self, PlayState* play);        // 0x482474
void EnRailgibud_Grab(EnRailgibud* self, PlayState* play);                 // 0x400ECC
void EnRailgibud_SetupWalkToPlayer(EnRailgibud* self);                     // 0x4EABEC
// mm's EnRailgibud_GrabFail; the game has two copies of its code (FUN_00483338, EnTalkGibud's).
void FUN_0045d990(EnRailgibud* self, PlayState* play); // 0x45D990

static void EnRailgibud_SetupWalkToHome(EnRailgibud* self) {
    SkelAnime_SetUnk89(&self->skelAnime, 0);
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_WALK);
    self->actor.speed = 0.4f * 2.0f / 3.0f;
    self->actionFunc = EnRailgibud_WalkToHome;
}

#ifdef __cplusplus
}
#endif

#endif
