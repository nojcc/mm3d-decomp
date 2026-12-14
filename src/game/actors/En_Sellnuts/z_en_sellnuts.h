// The Business Scrub who sells Magic Beans and flies off with his wares. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.h; its fields at MM3D's offsets, 0xAB0 past mm's.
#ifndef MM3D_Z_EN_SELLNUTS_H
#define MM3D_Z_EN_SELLNUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSellnuts;

typedef void (*EnSellnutsActionFunc)(struct EnSellnuts*, PlayState*);

typedef struct EnSellnuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0xAFC];
    /* 0xD7C */ EnSellnutsActionFunc actionFunc;
    /* 0xD80 */ ColliderCylinder collider;
    /* 0xDD8 */ s16 unk_328; // mm's name
    /* 0xDDA */ char unk_DDA[0x6];
    /* 0xDE0 */ Path* path;
    /* 0xDE4 */ s32 unk_334; // mm's names, after their offsets there
    /* 0xDE8 */ u16 unk_338; // mm's name
    /* 0xDEA */ s16 unk_33A; // mm's name
    /* 0xDEC */ s16 csId;
    /* 0xDEE */ char unk_DEE[0x2];
    /* 0xDF0 */ s16 unk_340; // mm's name: the text id
    /* 0xDF2 */ u16 unk_342;
    /* 0xDF4 */ s16 unk_344;
    /* 0xDF6 */ char unk_DF6[0x6];
    /* 0xDFC */ s16 animIndex;
    /* 0xDFE */ char unk_DFE[0x16];
    /* 0xE14 */ s16 unk_364;
    /* 0xE16 */ s16 unk_366;
    /* 0xE18 */ s16 unk_368;
} EnSellnuts;

extern u16 sEnSellnutsTextIds[];         // 0x00682D4C, mm's D_80ADD910
extern u16 sEnSellnutsExchangeTextIds[]; // 0x00682D64, mm's D_80ADD930

void func_80ADC6D0(EnSellnuts* self, PlayState* play); // 0x3DD014
void func_80ADB544(EnSellnuts* self, PlayState* play); // 0x3DD0C0
void func_80ADC580(EnSellnuts* self, PlayState* play); // 0x32FC34
void func_80ADB0D8(EnSellnuts* self, PlayState* play); // 0x4692A4
void func_80ADBFA0(EnSellnuts* self, PlayState* play); // 0x32FBCC
void func_80ADBCE4(EnSellnuts* self, PlayState* play); // 0x40CBE8

#ifdef __cplusplus
}
#endif

#endif
