// Madame Aroma. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Al/z_en_al.h and z_en_al.c (the animation enum), as far as the functions in this
// directory read it.
#ifndef MM3D_Z_EN_AL_H
#define MM3D_Z_EN_AL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnAlAnimation {
    /* -1 */ ENAL_ANIM_NONE = -1,
    /*  0 */ ENAL_ANIM_0,
    /*  1 */ ENAL_ANIM_1,
    /*  2 */ ENAL_ANIM_2,
    /*  3 */ ENAL_ANIM_3,
    /*  4 */ ENAL_ANIM_4,
    /*  5 */ ENAL_ANIM_5,
    /*  6 */ ENAL_ANIM_6,
    /*  7 */ ENAL_ANIM_7,
    /*  8 */ ENAL_ANIM_MAX
} EnAlAnimation;

#define MADAME_AROMA_LIMB_MAX 26

struct EnAl;

typedef void (*EnAlActionFunc)(struct EnAl*, PlayState*);

typedef struct EnAl {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[MADAME_AROMA_LIMB_MAX];
    /* 0x7CC */ SkelJoint morphTable[MADAME_AROMA_LIMB_MAX];
    /* 0xD14 */ EnAlActionFunc actionFunc;
    /* 0xD18 */ char unk_D18[0x184];
    /* 0xE9C */ ColliderCylinder unk_310;
    /* 0xEF4 */ u8 scheduleResult;
    /* 0xEF5 */ char unk_EF5[0xB];
    /* 0xF00 */ Actor* unk_368; // mm's unk_368
    /* 0xF04 */ char unk_F04[0x18];
    /* 0xF1C */ f32 animPlaySpeed;
    /* 0xF20 */ char unk_F20[0x18];
    /* 0xF38 */ s16 unk_4E4; // mm's unk_4E4
    /* 0xF3A */ s16 unk_4E6; // mm's unk_4E6
    /* 0xF3C */ s16 unk_4E8; // mm's unk_4E8
    /* 0xF3E */ char unk_F3E[0xE];
    /* 0xF4C */ s32 animIndex;
    /* 0xF50 */ char unk_F50[0x4];
} EnAl; // size = 0xF54

extern AnimationInfoS sEnAlAnimationInfo[];         // 0x0066EE00, mm's sAnimationInfo
extern ColliderCylinderInit sEnAlCylinderInit;      // 0x0066EDBC, mm's sCylinderInit
extern CollisionCheckInfoInit2 sEnAlColChkInfoInit; // 0x0066EDF4, mm's sColChkInfoInit

void EnAl_Init(Actor* thisx, PlayState* play);    // 0x2D9800
s32 func_80BDEA14(Actor* thisx, PlayState* play); // 0x517320
void FUN_00348640(EnAl* self, PlayState* play);   // 0x348640, mm's func_80BDF5E8
s32 FUN_0028f8dc(EnAl* self, s32 animIndex);      // 0x28F8DC, mm's EnAl_ChangeAnim
void FUN_00330798(EnAl* self, PlayState* play);   // 0x330798, mm's func_80BDEFE4

#ifdef __cplusplus
}
#endif

#endif
