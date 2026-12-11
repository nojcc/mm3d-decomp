// The wedding dress mannequin. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Drs/z_en_drs.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DRS_H
#define MM3D_Z_EN_DRS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDrs;

#define WEDDING_DRESS_MANNEQUIN_LIMB_MAX 3 // mm's 4
#define WEDDING_DRESS_MANNEQUIN_ANIM_IDLE 0

typedef void (*EnDrsActionFunc)(struct EnDrs*, PlayState*);

typedef struct EnDrs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ void* moonMaskModel; // MM3D's
    /* 0x288 */ SkelJoint jointTable[WEDDING_DRESS_MANNEQUIN_LIMB_MAX];
    /* 0x324 */ SkelJoint morphTable[WEDDING_DRESS_MANNEQUIN_LIMB_MAX];
    /* 0x3C0 */ EnDrsActionFunc actionFunc;
    /* 0x3C4 */ ColliderCylinder collider;
    /* 0x41C */ s8 moonMaskObjectSlot;
} EnDrs;

extern AnimationInfoS sEnDrsAnimationInfo[];         // 0x00674E84, mm's sAnimationInfo
extern ColliderCylinderInit sEnDrsCylinderInit;      // 0x00674E40, mm's sCylinderInit
extern CollisionCheckInfoInit2 sEnDrsColChkInfoInit; // 0x00674E78, mm's sColChkInfoInit

void EnDrs_Setup(EnDrs* self, PlayState* play); // 0x52D05C
void EnDrs_Draw(Actor* thisx, PlayState* play); // 0x397EAC
void EnDrs_Idle(EnDrs* self, PlayState* play);  // 0x52D1C0

#ifdef __cplusplus
}
#endif

#endif
