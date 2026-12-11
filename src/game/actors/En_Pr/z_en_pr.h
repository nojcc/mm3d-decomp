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
    /* 0x1F8 */ char unk_1F8[0x434];
    /* 0x62C */ EnPrActionFunc actionFunc;
    /* 0x630 */ char unk_630[0x2];
    /* 0x632 */ s16 unk_206;
    /* 0x634 */ char unk_634[0x24];
    /* 0x658 */ s16 unk_22C;
    /* 0x65A */ char unk_65A[0x7A];
    /* 0x6D4 */ f32 unk_2B4;
    /* 0x6D8 */ f32 unk_2B8;
    /* 0x6DC */ char unk_6DC[0xC];
    /* 0x6E8 */ f32 unk_2C8;
    /* 0x6EC */ char unk_6EC[0x14];
    /* 0x700 */ Vec3f unk_2E0;
} EnPr;

s32 func_80A324E0(EnPr* self, PlayState* play);  // 0x2A3D6C
void func_80A325E4(EnPr* self);                  // 0x542350
void func_80A32A40(EnPr* self, PlayState* play); // 0x37C614
void func_80A3289C(EnPr* self, PlayState* play); // 0x2C36C0

#ifdef __cplusplus
}
#endif

#endif
