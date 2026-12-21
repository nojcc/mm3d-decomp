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

typedef struct EnAl {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xC98];
    /* 0xF1C */ f32 animPlaySpeed;
    /* 0xF20 */ char unk_F20[0x2C];
    /* 0xF4C */ s32 animIndex;
} EnAl;

extern AnimationInfoS sEnAlAnimationInfo[]; // 0x0066EE00, mm's sAnimationInfo

#ifdef __cplusplus
}
#endif

#endif
