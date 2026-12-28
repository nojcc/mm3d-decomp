// Mutoh, the carpenters' boss. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Muto/z_en_muto.h, as far as the C in this repository reads it.
#ifndef MM3D_Z_EN_MUTO_H
#define MM3D_Z_EN_MUTO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMuto;

typedef void (*EnMutoActionFunc)(struct EnMuto*, PlayState*);

typedef struct EnMuto {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x888];
    /* 0xB0C */ EnMutoActionFunc actionFunc;
    /* 0xB10 */ char unk_B10[0x20];
    /* 0xB30 */ s16 isInDialogue;
    /* 0xB32 */ s16 textIdIndex;
    /* 0xB34 */ s16 yawTowardsTarget;
    /* 0xB38 */ s32 isInMayorsRoom;
    /* 0xB3C */ s32 shouldSetHeadRotation;
    /* 0xB40 */ Actor* targetActor; // mm's 0x288; EnDt_FinishMeetingCutscene sets it
    /* 0xB44 */ s32 cutsceneState;
    /* 0xB48 */ s32 animIndex;
    /* 0xB4C */ ColliderCylinder collider;
} EnMuto;

extern u16 sTextIds[]; // 0x0067EFD0

void FUN_00363098(Actor* thisx, PlayState* play);      // 0x363098, mm's EnMuto_Destroy
void EnMuto_ChangeAnim(EnMuto* self, s32 animIndex);   // 0x2F64E8
void FUN_0030b724(EnMuto* self);                       // 0x30B724, mm's EnMuto_SetupIdle
void EnMuto_InDialogue(EnMuto* self, PlayState* play); // 0x567E54
void EnMuto_Idle(EnMuto* self, PlayState* play);       // 0x56C2FC

#ifdef __cplusplus
}
#endif

#endif
