// Biggoron. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dai/z_en_dai.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DAI_H
#define MM3D_Z_EN_DAI_H

#include "global.h"
#include "unk_17f1f4.h"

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
    /* 0x0284 */ char unk_284[0x888];
    /* 0x0B0C */ void* models[16];         // MM3D's: EnDai_Init makes them with FUN_001fd6f4
    /* 0x0B4C */ Unk1D7194 unk_B4C;        // MM3D's: EnDai_Init constructs it in place
    /* 0x10E8 */ FaceAnimations faceAnims; // MM3D's
    /* 0x12D8 */ char unk_12D8[0x45C];
    /* 0x1734 */ s32 animIndex;
    /* 0x1738 */ void* unk_1738; // MM3D's: made by FUN_0020b054, freed with FUN_0020b8b8
    /* 0x173C */ void* unk_173C; // MM3D's: likewise
    /* 0x1740 */ char unk_1740[0x2140];
} EnDai; // size = 0x3880, the profile's

extern AnimationInfoS sEnDaiAnimationInfo[]; // 0x00672B70, mm's sAnimationInfo

void EnDai_Destroy(Actor* thisx, PlayState* play); // 0x31DDB0
s32 EnDai_ChangeAnim(EnDai* self, s32 animIndex);  // 0x2B4E34

#ifdef __cplusplus
}
#endif

#endif
