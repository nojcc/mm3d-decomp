// Biggoron. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dai/z_en_dai.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DAI_H
#define MM3D_Z_EN_DAI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// mm's EnDaiAnimation (z_en_dai.c), sAnimationInfo's indices.
typedef enum EnDaiAnimation {
    /* -1 */ ENDAI_ANIM_NONE = -1,
    /*  0 */ ENDAI_ANIM_0,
    /*  1 */ ENDAI_ANIM_1,
    /*  2 */ ENDAI_ANIM_2,
    /*  3 */ ENDAI_ANIM_3,
    /*  4 */ ENDAI_ANIM_4,
    /*  5 */ ENDAI_ANIM_5,
    /*  6 */ ENDAI_ANIM_6,
    /*  7 */ ENDAI_ANIM_7,
    /*  8 */ ENDAI_ANIM_8,
    /*  9 */ ENDAI_ANIM_MAX
} EnDaiAnimation;

typedef struct EnDai {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0280 */ char unk_280[0x14B4];
    /* 0x1734 */ s32 animIndex;
} EnDai;

extern AnimationInfoS sEnDaiAnimationInfo[]; // 0x00672B70, mm's sAnimationInfo

s32 EnDai_ChangeAnim(EnDai* self, s32 animIndex); // 0x2B4E34

#ifdef __cplusplus
}
#endif

#endif
