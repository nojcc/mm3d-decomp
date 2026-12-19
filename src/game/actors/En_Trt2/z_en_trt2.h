// Kotake, flying in the Southern Swamp. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Trt2/z_en_trt2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRT2_H
#define MM3D_Z_EN_TRT2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTrt2;

typedef void (*EnTrt2UnkFunc)(struct EnTrt2*);
typedef void (*EnTrt2ActionFunc)(struct EnTrt2*, PlayState*);

typedef struct EnTrt2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ SkelAnime skelAnime;
    /* 0x290 */ char unk_290[0xCD8];
    /* 0xF68 */ struct Path* path;
    /* 0xF6C */ s32 unk_F6C; // mm's unk_1E4
    /* 0xF70 */ char unk_F70[0x78];
    /* 0xFE8 */ u16 unk_FE8; // mm's unk_3A8
    /* 0xFEA */ char unk_FEA[0x4];
    /* 0xFEE */ s16 unk_FEE; // mm's unk_3AE
    /* 0xFF0 */ s16 unk_3B0; // mm's name
    /* 0xFF2 */ s16 unk_FF2; // mm's unk_3B2
    /* 0xFF4 */ char unk_FF4[0x2];
    /* 0xFF6 */ s16 unk_3B6; // mm's unk_3B6, the blink timer
    /* 0xFF8 */ s16 unk_3B8; // mm's unk_3B8, the blink index
    /* 0xFFA */ char unk_FFA[0x2];
    /* 0xFFC */ EnTrt2UnkFunc unk_3BC; // mm's name
    /* 0x1000 */ s16 unk_3C0;          // mm's name
    /* 0x1002 */ char unk_1002[0x16];
    /* 0x1018 */ u8 unk_1018; // mm's unk_3D8
    /* 0x1019 */ u8 unk_1019; // mm's unk_3D9
    /* 0x101A */ s16 csId;
} EnTrt2;

#define ENTRT2_GET_PATH_INDEX(thisx) (((thisx)->params & 0xFC00) >> 0xA)
#define ENTRT2_PATH_INDEX_NONE 0x3F

typedef enum Trt2Animation {
    /* 6 */ TRT2_ANIM_HOVER = 6,
    /* 7 */ TRT2_ANIM_FLY_LOOK_AROUND,
    /* 8 */ TRT2_ANIM_FLY_DOWN,
    /* 9 */ TRT2_ANIM_FLY = 9
} Trt2Animation;

extern struct AnimationInfo sEnTrt2AnimationInfo[]; // 0x006865EC, mm's sAnimationInfo
extern EnTrt2ActionFunc sEnTrt2Actions[];           // 0x006866F0, mm's D_80AD5910

void func_80AD3A24(struct EnTrt2* self, PlayState* play); // 0x246DF0
void func_80AD3B6C(struct EnTrt2* self, PlayState* play); // 0x5486CC
void func_80AD3BE4(struct EnTrt2* self, PlayState* play); // 0x548630
void FUN_00548908(struct EnTrt2* self);                   // 0x548908, mm's func_80AD4608
void EnTrt2_ChangeAnim(SkelAnime* skelAnime, struct AnimationInfo* animInfo, s32 animIndex); // 0x5305B0

#ifdef __cplusplus
}
#endif

#endif
