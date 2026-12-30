// The Business Scrub who sells Magic Beans and flies off with his wares. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.h; its fields at MM3D's offsets, 0xAB0 past mm's.
#ifndef MM3D_Z_EN_SELLNUTS_H
#define MM3D_Z_EN_SELLNUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnSellnutsAnimation {
    /*  0 */ ENSELLNUTS_ANIM_0,
    /*  1 */ ENSELLNUTS_ANIM_1,
    /*  2 */ ENSELLNUTS_ANIM_2,
    /*  3 */ ENSELLNUTS_ANIM_3,
    /*  4 */ ENSELLNUTS_ANIM_4,
    /*  5 */ ENSELLNUTS_ANIM_5,
    /*  6 */ ENSELLNUTS_ANIM_6,
    /*  7 */ ENSELLNUTS_ANIM_7,
    /*  8 */ ENSELLNUTS_ANIM_8,
    /*  9 */ ENSELLNUTS_ANIM_9,
    /* 10 */ ENSELLNUTS_ANIM_10,
    /* 11 */ ENSELLNUTS_ANIM_11,
    /* 12 */ ENSELLNUTS_ANIM_12,
    /* 13 */ ENSELLNUTS_ANIM_13,
    /* 14 */ ENSELLNUTS_ANIM_14,
    /* 15 */ ENSELLNUTS_ANIM_15,
    /* 16 */ ENSELLNUTS_ANIM_16,
    /* 17 */ ENSELLNUTS_ANIM_17,
    /* 18 */ ENSELLNUTS_ANIM_18,
    /* 19 */ ENSELLNUTS_ANIM_19,
    /* 20 */ ENSELLNUTS_ANIM_20,
    /* 21 */ ENSELLNUTS_ANIM_21,
    /* 22 */ ENSELLNUTS_ANIM_22,
    /* 23 */ ENSELLNUTS_ANIM_MAX
} EnSellnutsAnimation; // mm's

struct EnSellnuts;

typedef void (*EnSellnutsActionFunc)(struct EnSellnuts*, PlayState*);

typedef struct EnSellnuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xAF8];
    /* 0xD7C */ EnSellnutsActionFunc actionFunc;
    /* 0xD80 */ ColliderCylinder collider;
    /* 0xDD8 */ s16 unk_328; // mm's name
    /* 0xDDA */ char unk_DDA[0x2];
    /* 0xDDC */ f32 unk_32C; // mm's name
    /* 0xDE0 */ Path* path;
    /* 0xDE4 */ s32 unk_334; // mm's names, after their offsets there
    /* 0xDE8 */ u16 unk_338; // mm's name
    /* 0xDEA */ u16 unk_33A; // mm's name
    /* 0xDEC */ s16 csId;
    /* 0xDEE */ char unk_DEE[0x2];
    /* 0xDF0 */ u16 unk_340; // mm's name: the text id
    /* 0xDF2 */ u16 unk_342;
    /* 0xDF4 */ s16 unk_344;
    /* 0xDF6 */ char unk_DF6[0x4];
    /* 0xDFA */ s16 unk_34A; // mm's name
    /* 0xDFC */ s16 animIndex;
    /* 0xDFE */ s16 unk_DFE; // mm's unk_34E: the wait before the next animation
    /* 0xE00 */ s16 unk_350; // mm's name, after its offset there
    /* 0xE02 */ char unk_E02[0xE];
    /* 0xE10 */ f32 unk_360; // mm's name
    /* 0xE14 */ s16 unk_364;
    /* 0xE16 */ s16 unk_366;
    /* 0xE18 */ s16 unk_368;
} EnSellnuts;

extern u16 sEnSellnutsTextIds[];         // 0x00682D4C, mm's D_80ADD910
extern u16 sEnSellnutsExchangeTextIds[]; // 0x00682D64, mm's D_80ADD930

extern u16 D_00682D58[]; // 0x00682D58
extern u16 D_00682D5E[]; // 0x00682D5E
extern u16 D_00682D6A[]; // 0x00682D6A

void func_80ADBAB8(EnSellnuts* self, PlayState* play); // 0x3B5504
void func_80ADBBEC(EnSellnuts* self, PlayState* play); // 0x3B5368
void func_80ADCC04(EnSellnuts* self, PlayState* play); // 0x2ECD50
void func_80ADCD3C(EnSellnuts* self, PlayState* play); // 0x2BA6DC
void func_80ADB254(EnSellnuts* self, PlayState* play); // 0x2BAA30
void FUN_002ec758(EnSellnuts* self, PlayState* play);  // 0x2EC758, where mm sets func_80ADB4F4
void func_80ADBD64(EnSellnuts* self, PlayState* play); // 0x3B53EC
void FUN_002ec4b4(EnSellnuts* self, PlayState* play);  // 0x2EC4B4, where mm sets func_80ADBE80
void FUN_0040cc58(EnSellnuts* self, PlayState* play);  // 0x40CC58, where mm sets func_80ADB924
void func_80ADC6D0(EnSellnuts* self, PlayState* play); // 0x3DD014
void func_80ADB544(EnSellnuts* self, PlayState* play); // 0x3DD0C0
void func_80ADC580(EnSellnuts* self, PlayState* play); // 0x32FC34
void func_80ADB0D8(EnSellnuts* self, PlayState* play); // 0x4692A4
void func_80ADBFA0(EnSellnuts* self, PlayState* play); // 0x32FBCC
void func_80ADBCE4(EnSellnuts* self, PlayState* play); // 0x40CBE8
void FUN_00431f90(Actor* thisx, PlayState* play);      // 0x431F90, mm's EnSellnuts_Destroy
void EnSellnuts_Draw(Actor* thisx, PlayState* play);   // 0x482784, the draw slot of the profile at 0x682F20
void FUN_00493f90(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x493F90, the draw's limb callback

void func_80ADC034(EnSellnuts* self, PlayState* play); // 0x2ECFB0
void func_80ADC37C(EnSellnuts* self, PlayState* play); // 0x2ECAA8

static inline s32 FUN_00315444Inline(SkelAnime* skelAnime, AnimationInfoS* animationInfo, s32 animIndex) {
    s32 ret = SubS_ChangeAnimationByInfoS(skelAnime, animationInfo, animIndex);

    if (animationInfo[animIndex].animation == 14) {
        SkelAnime_SetUnk89(skelAnime, true);
    } else {
        SkelAnime_SetUnk89(skelAnime, false);
    }
    return ret;
}

#ifdef __cplusplus
}
#endif

#endif
