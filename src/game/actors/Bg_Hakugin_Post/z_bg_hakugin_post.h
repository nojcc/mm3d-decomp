// A post in the Snowhead mountain. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Hakugin_Post/z_bg_hakugin_post.h, as far as func_80A9CCA0 reads it.
// MM3D's DynaPolyActor is 0xB0 bytes past mm's, and the fields below follow it.
#ifndef MM3D_Z_BG_HAKUGIN_POST_H
#define MM3D_Z_BG_HAKUGIN_POST_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgHakuginPost;

typedef void (*BgHakuginPostActionFunc)(struct BgHakuginPost*, PlayState*);
typedef void (*BgHakuginPostFunc)(struct BgHakuginPost*);

typedef struct BgHakuginPost {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgHakuginPostActionFunc actionFunc;
    /* 0x210 */ f32 unk_160;
    /* 0x214 */ f32 unk_164;
    /* 0x218 */ f32 unk_168;
    /* 0x21C */ f32 unk_16C;
    /* 0x220 */ s32 unk_170;
    /* 0x224 */ s32 unk_174;
    /* 0x228 */ s8 unk_178;
    /* 0x229 */ s8 unk_179;
    /* 0x22A */ char unk_22A[0x2];
    /* 0x22C */ BgHakuginPostFunc unkFunc;
    /* 0x230 */ s16 csLength;
    /* 0x232 */ s16 additionalCsLength;
    /* 0x234 */ s16 csId;
    /* 0x236 */ s16 additionalCsId;
} BgHakuginPost;

void func_80A9CD00(BgHakuginPost* self);                  // 0x416EC0
void func_80A9CD14(BgHakuginPost* self, PlayState* play); // 0x3105A8
void func_80A9CE00(BgHakuginPost* self);                  // 0x2AC360
void FUN_0046e244(BgHakuginPost* self, PlayState* play);  // 0x46E244, mm's func_80A9D260
void FUN_0046e1fc(BgHakuginPost* self, PlayState* play);  // 0x46E1FC, mm's func_80A9D434
void func_80A9CCA0(BgHakuginPost* self, PlayState* play); // 0x54182C

#ifdef __cplusplus
}
#endif

#endif
