// The Desbreko. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pr/z_en_pr.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PR_H
#define MM3D_Z_EN_PR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPr;

typedef void (*EnPrActionFunc)(struct EnPr*, PlayState*);

typedef struct EnPr {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3A8];
    /* 0x62C */ EnPrActionFunc actionFunc;
    /* 0x630 */ char unk_630[0x2];
    /* 0x632 */ s16 unk_206;
    /* 0x634 */ char unk_634[0x2];
    /* 0x636 */ s16 unk_20A;
    /* 0x638 */ char unk_638[0x2];
    /* 0x63A */ s16 unk_20E;
    /* 0x63C */ char unk_63C[0x4];
    /* 0x640 */ s16 unk_214; // mm's name, after its offset there
    /* 0x642 */ s16 unk_216;
    /* 0x644 */ char unk_644[0x4];
    /* 0x648 */ s32 animIndex;
    /* 0x64C */ char unk_64C[0xC];
    /* 0x658 */ s16 unk_22C;
    /* 0x65A */ char unk_65A[0x7A];
    /* 0x6D4 */ f32 unk_2B4;
    /* 0x6D8 */ f32 unk_2B8;
    /* 0x6DC */ f32 animEndFrame;
    /* 0x6E0 */ f32 unk_2C0;
    /* 0x6E4 */ f32 unk_2C4;
    /* 0x6E8 */ f32 unk_2C8;
    /* 0x6EC */ char unk_6EC[0x14];
    /* 0x700 */ Vec3f unk_2E0;
    /* 0x70C */ char unk_70C[0x10];
    /* 0x71C */ ColliderCylinder collider;
} EnPr;

s32 func_80A324E0(EnPr* self, PlayState* play);   // 0x2A3D6C
s32 func_80A325E4(EnPr* self);                    // 0x542350
void func_80A32A40(EnPr* self, PlayState* play);  // 0x37C614
void func_80A3289C(EnPr* self, PlayState* play);  // 0x2C36C0
void func_80A32984(EnPr* self, PlayState* play);  // 0x3BB69C
void EnPr_ChangeAnim(EnPr* self, s32 animIndex);  // 0x2F750C
void func_80A32B20(EnPr* self, PlayState* play);  // 0x3062A0
void func_80A32740(EnPr* self, PlayState* play);  // 0x5616F4
void func_80A32F48(EnPr* self, PlayState* play);  // 0x5510DC
void func_80A32EA4(EnPr* self, PlayState* play);  // 0x27A748
void func_80A32D28(EnPr* self, PlayState* play);  // 0x2FC008
void FUN_002e66ec(Actor* thisx, PlayState* play); // 0x2E66EC, mm's EnPr_Destroy
extern f32 D_80A338C0[];                          // 0x681690

#define ENPR_ANIM_0 0
#define ENPR_ANIM_3 3

static inline void func_80A32854(EnPr* self) {
    if (self->animIndex != ENPR_ANIM_0) {
        EnPr_ChangeAnim(self, ENPR_ANIM_0);
    }
    self->unk_206 = 1;
    self->actionFunc = func_80A3289C;
}

#ifdef __cplusplus
}
#endif

#endif
