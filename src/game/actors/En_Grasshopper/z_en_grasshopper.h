// The Dragonfly. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GRASSHOPPER_H
#define MM3D_Z_EN_GRASSHOPPER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGrasshopper;

// MM3D's dragonfly has 8 body parts where mm's has 12.
#define DRAGONFLY_BODYPART_MAX 8
#define DRAGONFLY_LIMB_MAX 23
#define DRAGONFLY_GET_TYPE(thisx) ((thisx)->params)
#define DRAGONFLY_TYPE_UNUSED_NORMAL (-1)
#define DRAGONFLY_TYPE_NORMAL 0
#define DRAGONFLY_TYPE_GROWS_WHEN_SPAWNED 1
extern s32 D_0079A7E4[5];             // mm's sOccupiedIndices
#define ENGRASSHOPPER_SKEL_ANIM_FLY 3 // gDragonflyFlyAnim's index in the object

typedef void (*EnGrasshopperActionFunc)(struct EnGrasshopper*, PlayState*);

typedef struct EnGrasshopper {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[DRAGONFLY_LIMB_MAX];
    /* 0x730 */ SkelJoint morphTable[DRAGONFLY_LIMB_MAX];
    /* 0xBDC */ EnGrasshopperActionFunc actionFunc;
    /* 0xBE0 */ u8 decision;
    /* 0xBE1 */ char unk_BE1[0x3];
    /* 0xBE4 */ s16 timer;
    /* 0xBE6 */ s16 waitTimer;
    /* 0xBE8 */ s16 postBankTimer;
    /* 0xBEA */ s16 drawDmgEffTimer;
    /* 0xBEC */ s16 drawDmgEffType;
    /* 0xBEE */ char unk_BEE[0xA];
    /* 0xBF8 */ Vec3f bodyPartsPos[DRAGONFLY_BODYPART_MAX];
    /* 0xC58 */ char unk_C58[0x2];
    /* 0xC5A */ s16 splashCount;
    /* 0xC5C */ s16 action;
    /* 0xC5E */ s16 index;
    /* 0xC60 */ s16 bankState;
    /* 0xC62 */ s16 type;
    /* 0xC64 */ f32 dragonflyScale;
    /* 0xC68 */ f32 angularVelocity;
    /* 0xC6C */ f32 animEndFrame;
    /* 0xC70 */ f32 approachSpeed;
    /* 0xC74 */ f32 baseFlyHeight;
    /* 0xC78 */ f32 targetPosY;
    /* 0xC7C */ Vec3s targetRot;
    /* 0xC82 */ char unk_C82[0x2];
    /* 0xC84 */ Vec3f flyingHomePos;
    /* 0xC90 */ s16 bobPhase;
    /* 0xC92 */ char unk_C92[0x26];
    /* 0xCB8 */ Vec3f targetApproachPos;
    /* 0xCC4 */ Vec3f tailTipPos;
    /* 0xCD0 */ char unk_CD0[0x120];
    /* 0xDF0 */ f32 waterSurface;
    /* 0xDF4 */ char unk_DF4[0xC];
    /* 0xE00 */ Vec3s targetBankRot;
    /* 0xE08 */ ColliderJntSph collider;
    /* 0xE28 */ ColliderJntSphElement colliderElements[2];
    /* 0xEC8 */ char unk_EC8[0x600];
    /* 0x14C8 */ void* unk_14C8;
    /* 0x14CC */ s16 unk_14CC; // frames left once it has landed (FUN_002c6898)
    /* 0x14CE */ char unk_14CE[0x2];
} EnGrasshopper; // size = 0x14D0, the profile's

typedef enum EnGrasshopperAction {
    /* 0 */ DRAGONFLY_ACTION_FLY,
    /* 1 */ DRAGONFLY_ACTION_ROAM_IN_CIRCLES = 1,
    /* 4 */ DRAGONFLY_ACTION_DECIDE_ACTION = 4,
    /* 10 */ DRAGONFLY_ACTION_FALL = 10
} EnGrasshopperAction;

typedef enum EnGrasshopperAnimation {
    /* 0 */ DRAGONFLY_ANIM_RAISE_TAIL,
    /* 1 */ DRAGONFLY_ANIM_LOWER_TAIL,
    /* 2 */ DRAGONFLY_ANIM_FLY,
    /* 3 */ DRAGONFLY_ANIM_ATTACK,
    /* 4 */ DRAGONFLY_ANIM_HOVER,
    /* 5 */ DRAGONFLY_ANIM_DAMAGE,
    /* 6 */ DRAGONFLY_ANIM_DEAD,
    /* 7 */ DRAGONFLY_ANIM_FALL
} EnGrasshopperAnimation;

typedef enum EnGrasshopperDecision {
    /* 0 */ DRAGONFLY_DECISION_ATTACK,
    /* 1 */ DRAGONFLY_DECISION_FLY,
    /* 2 */ DRAGONFLY_DECISION_ROAM_IN_CIRCLES // never used in the final game (mm's note)
} EnGrasshopperDecision;

typedef enum EnGrasshopperBankState {
    /* 0 */ DRAGONFLY_BANK_STATE_BANKING,
    /* 1 */ DRAGONFLY_BANK_STATE_DONE
} EnGrasshopperBankState;

#define NA_SE_EN_BATTA_FLY 0x1000508 // SFX_FLAG folded in

// mm's sAnimations and sAnimationModes, by DRAGONFLY_ANIM_*.
extern struct AnimationHeader* sEnGrasshopperAnimations[]; // 0x0067844C, mm's sAnimations; the animations by index
extern u8 sEnGrasshopperAnimationModes[];                  // 0x00678470, mm's sAnimationModes

void EnGrasshopper_Bounced(EnGrasshopper* self, PlayState* play);         // 0x46CE40
void EnGrasshopper_RoamInCircles(EnGrasshopper* self, PlayState* play);   // 0x37E490
void EnGrasshopper_ChangeAnim(EnGrasshopper* self, s32 animIndex);        // 0x2F6704
void EnGrasshopper_SetupFly(EnGrasshopper* self);                         // 0x443F5C
void EnGrasshopper_Fly(EnGrasshopper* self, PlayState* play);             // 0x33AA2C
void EnGrasshopper_Fall(EnGrasshopper* self, PlayState* play);            // 0x2C2368
void FUN_002c6898(EnGrasshopper* self, PlayState* play);                  // 0x2C6898
void EnGrasshopper_DecideAction(EnGrasshopper* self, PlayState* play);    // 0x4ADB1C
void EnGrasshopper_ApproachPlayer(EnGrasshopper* self, PlayState* play);  // 0x3E52D4
void EnGrasshopper_WaitAfterAttack(EnGrasshopper* self, PlayState* play); // 0x37A0D0
void EnGrasshopper_Damaged(EnGrasshopper* self, PlayState* play);         // 0x278B18

#ifdef __cplusplus
}
#endif

#endif
