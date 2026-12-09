// The hand in the Stock Pot Inn's toilet. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bjt/z_en_bjt.h; its fields at MM3D's offsets.
#ifndef MM3D_Z_EN_BJT_H
#define MM3D_Z_EN_BJT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBjt;

typedef void (*EnBjtActionFunc)(struct EnBjt*, PlayState*);

#define TOILET_HAND_LIMB_MAX 6

typedef struct EnBjt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ZARInfo* zarInfo; // MM3D's: the object's archive (Actor_GetObjectZARInfo), for the skeleton
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x4];
    /* 0x288 */ EnBjtActionFunc actionFunc;
    /* 0x28C */ ColliderCylinder collider;
    /* 0x2E4 */ u8 scheduleResult;
    /* 0x2E8 */ s32 msgScriptPos;
    /* 0x2EC */ SkelJoint jointTable[TOILET_HAND_LIMB_MAX];
    /* 0x424 */ SkelJoint morphTable[TOILET_HAND_LIMB_MAX];
    /* 0x55C */ u16 stateFlags;
    /* 0x55E */ u16 textId;
    /* 0x560 */ f32 animPlaySpeed;
    /* 0x564 */ f32 heightOffset;
    /* 0x568 */ s16 behaviour;
    /* 0x56A */ s16 timer;
    /* 0x56C */ char unk_56C[0x4];
    /* 0x570 */ s32 playedSfx; // to only play once
    /* 0x574 */ MsgScriptCallback msgScriptCallback;
    /* 0x578 */ s32 animIndex;
    /* 0x57C */ char unk_57C[0x8];
} EnBjt; // size = 0x584

void EnBjt_Init(Actor* thisx, PlayState* play);           // 0x31C324
void FUN_0031c470(Actor* thisx, PlayState* play);         // 0x31C470
void EnBjt_Update(Actor* thisx, PlayState* play);         // 0x3915D8
void FUN_003915ac(Actor* thisx, PlayState* play);         // 0x3915AC
s32 EnBjt_ChangeAnim(EnBjt* self, s32 animIndex);         // 0x2B4B48
s32 EnBjt_ChooseBehaviour(Actor* thisx, PlayState* play); // 0x530CB0
void EnBjt_Talk(EnBjt* self, PlayState* play);            // 0x52ABD0
void EnBjt_FollowSchedule(EnBjt* self, PlayState* play);  // 0x52AC7C

#ifdef __cplusplus
}
#endif

#endif
