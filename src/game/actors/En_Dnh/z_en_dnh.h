// Koume at the Tourist Center's boat kiosk. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dnh/z_en_dnh.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNH_H
#define MM3D_Z_EN_DNH_H

#include "global.h"
#include "z3Dmsgevent.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDnh;

typedef void (*EnDnhActionFunc)(struct EnDnh*, PlayState*);

#define KOUME_KIOSK_LIMB_MAX 1 // MM3D's skeleton (mm's KOUME_KIOSK_LIMB_MAX is 2)

typedef struct EnDnh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnDnhActionFunc actionFunc;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x4];
    /* 0x288 */ SkelJoint jointTable[KOUME_KIOSK_LIMB_MAX];
    /* 0x2BC */ SkelJoint morphTable[KOUME_KIOSK_LIMB_MAX];
    /* 0x2F0 */ char faceAnims[0x1F0]; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0x4E0 */ u16 unk18C;            // mm's names, after their offsets there
    /* 0x4E4 */ MsgScript* msgScript;
    /* 0x4E8 */ s32 msgScriptPos;
    /* 0x4EC */ s16 unk198;
    /* 0x4EE */ char pad19A[0x2];
    /* 0x4F0 */ s16 blinkTimer;
    /* 0x4F2 */ s16 eyeTexIndex;
    /* 0x4F4 */ MsgScriptCallback msgScriptCallback;
} EnDnh;

typedef enum EnDnhAnimation {
    /* 0 */ ENDNH_ANIM_HEAD_MOVING
} EnDnhAnimation;

#define EVENTINF_35 0x35
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))

extern AnimationInfoS sEnDnhAnimationInfo[]; // 0x00673994, mm's sAnimationInfo

void EnDnh_Init(Actor* thisx, PlayState* play);     // 0x31E220
void EnDnh_DoNothing(EnDnh* self, PlayState* play); // 0x52BE3C
s32 func_80A50D40(Actor* thisx, PlayState* play);   // 0x5315F4

#ifdef __cplusplus
}
#endif

#endif
