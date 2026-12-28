// The Hiploop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pp/z_en_pp.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PP_H
#define MM3D_Z_EN_PP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPp;

typedef void (*EnPpActionFunc)(struct EnPp*, PlayState*);

typedef struct EnPp {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xBCC];
    /* 0xE50 */ EnPpActionFunc actionFunc;
    /* 0xE54 */ s16 chargesInStraightLines; // If false, the Hiploop will instead charge directly at the player.
    /* 0xE56 */ char unk_E56[0x2];
    /* 0xE58 */ s16 action;
    /* 0xE5A */ s16 timer;
    /* 0xE5C */ s16 secondaryTimer;
    /* 0xE5E */ char unk_E5E[0x2];
    /* 0xE60 */ s16 targetRotY;
    /* 0xE62 */ union {
        s16 isCharging;
        s16 hasLandedFromJump;
        s16 maskDetachState;
    } actionVar;
    /* 0xE64 */ s16 maskBounceAngularVelocity;
    /* 0xE66 */ char unk_E66[0x2];
    /* 0xE68 */ f32 animEndFrame;
    /* 0xE6C */ f32 chargeAndBounceSpeed;
    /* 0xE70 */ Vec3f ledgeCheckPos[3];
    /* 0xE94 */ Vec3f wallCheckPos;
    /* 0xEA0 */ Vec3f backFootPos[2];
    /* 0xEB8 */ Vec3f maskFlamesBasePos;
    /* 0xEC4 */ Vec3f maskPos;
    /* 0xED0 */ Vec3f maskRot;
    /* 0xEDC */ Vec3f maskVelocity;
    /* 0xEE8 */ Vec3f targetPos;
    /* 0xEF4 */ Vec3f fragmentPos;
    /* 0xF00 */ s32 fragmentFlameCount;
    /* 0xF04 */ Vec3f fragmentFlamesPos[10];
    /* 0xF7C */ Vec3s fragmentAngularVelocity;
    /* 0xF82 */ s16 drawDmgEffTimer;
    /* 0xF84 */ s16 drawDmgEffType;
    /* 0xF86 */ char unk_F86[0x12];
    /* 0xF98 */ union {
        Vec3f bodyPartsPos[11];
        // The masked Hiploop's once its mask has come off (EnPp_Mask_Detach), when it is only the mask and no longer
        // uses bodyPartsPos.
        struct {
            /* 0x0 */ Vec3f unk_0;
            /* 0xC */ f32 accelY; // mm's maskAccelY
        } mask;
    };
    /* 0x101C */ char unk_101C[0xF4];
    /* 0x1110 */ s32 animIndex;
    /* 0x1114 */ Vec3f damagedVelocity;
} EnPp;

#define EN_PP_BODYPART_MAX 11
#define EN_PP_ANIM_TURN_TO_FACE_PLAYER 7
#define EN_PP_ACTION_IDLE 0
#define EN_PP_ACTION_CHARGE 1
#define EN_PP_ANIM_LAND 9
#define EN_PP_GET_TYPE(thisx) ((thisx)->params)
#define EN_PP_TYPE_FRAGMENT_BODY 13 // MM3D's limb numbering (mm's 8, HIPLOOP_LIMB_BODY + EN_PP_TYPE_FRAGMENT_BASE)
#define EN_PP_TYPE_UNMASKED 2
#define EN_PP_ACTION_DEAD 9
#define EN_PP_ACTION_SPAWN_BODY_PARTS 11
#define EN_PP_ACTION_DONE_SPAWNING_BODY_PARTS 12
#define EN_PP_ACTION_BODY_PART_MOVE 13
#define EN_PP_ANIM_WIND_UP 2
#define EN_PP_ANIM_DAMAGE 5
#define EN_PP_ACTION_MASK_DEAD 10
#define EN_PP_COLLISION_RESULT_ABOUT_TO_RUN_OFF_LEDGE 2
#define EN_PP_COLLISION_RESULT_OK 0
#define EN_PP_COLLISION_RESULT_ABOUT_TO_RUN_INTO_WALL 1
#define EN_PP_ACTION_DAMAGED 8
#define EN_PP_MASK_DETACH_STATE_START 0
#define EN_PP_MASK_DETACH_STATE_FALL 1
#define EN_PP_MASK_DETACH_STATE_DIE 2

void EnPp_ChangeAnim(EnPp* self, s32 animIndex); // 0x2F746C
void EnPp_Charge(EnPp* self, PlayState* play);   // 0x54095C
void FUN_0043e610(EnPp* self);                   // 0x43E610, mm's EnPp_SetupIdle
void EnPp_SetupCharge(EnPp* self);               // 0x2C7864: inlined in z_en_pp.cpp, called in z_en_pp_2.cpp
void EnPp_Bounced(EnPp* self, PlayState* play);  // 0x3BD0E0
void EnPp_Idle(EnPp* self, PlayState* play);     // 0x574330
s32 EnPp_PointlessPosCheck(EnPp* self);          // 0x3E9180

void EnPp_SpawnDust(EnPp* self, PlayState* play);     // 0x2C2A80
void EnPp_Dead(EnPp* self, PlayState* play);          // 0x550E48
void EnPp_SetupDead(EnPp* self, PlayState* play);     // 0x2F9608
s32 EnPp_CheckCollision(EnPp* self, PlayState* play); // 0x334F8C

extern s16 sLedgeCheckAngles[3]; // 0x00681514: EnPp_CheckCollision's

// mm's sAnimations and sAnimationModes, by EN_PP_ANIM_*.
extern struct AnimationHeader* sEnPpAnimations[]; // 0x006815AC, mm's sAnimations; the animations by index
extern u8 sEnPpAnimationModes[];                  // 0x006815D4, mm's sAnimationModes

#ifdef __cplusplus
}
#endif

#endif
