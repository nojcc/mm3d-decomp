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
    /* 0x280 */ char unk_280[0xBD0];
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
    } actionVar;
    /* 0xE64 */ char unk_E64[0x4];
    /* 0xE68 */ f32 animEndFrame;
    /* 0xE6C */ f32 chargeAndBounceSpeed;
    /* 0xE70 */ char unk_E70[0x78];
    /* 0xEE8 */ Vec3f targetPos;
    /* 0xEF4 */ Vec3f fragmentPos;
    /* 0xF00 */ s32 fragmentFlameCount;
    /* 0xF04 */ Vec3f fragmentFlamesPos[10];
    /* 0xF7C */ Vec3s fragmentAngularVelocity;
    /* 0xF82 */ s16 drawDmgEffTimer;
    /* 0xF84 */ s16 drawDmgEffType;
    /* 0xF86 */ char unk_F86[0x12];
    /* 0xF98 */ Vec3f bodyPartsPos[11];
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

void EnPp_ChangeAnim(EnPp* self, s32 animIndex); // 0x2F746C
void EnPp_Charge(EnPp* self, PlayState* play);   // 0x54095C
void EnPp_SetupCharge(EnPp* self);               // 0x2C7864: inlined in z_en_pp.cpp, called in z_en_pp_2.cpp
void EnPp_Bounced(EnPp* self, PlayState* play);  // 0x3BD0E0
void EnPp_Idle(EnPp* self, PlayState* play);     // 0x574330
s32 EnPp_PointlessPosCheck(EnPp* self);          // 0x3E9180

void EnPp_SpawnDust(EnPp* self, PlayState* play); // 0x2C2A80
void EnPp_Dead(EnPp* self, PlayState* play);      // 0x550E48

#ifdef __cplusplus
}
#endif

#endif
