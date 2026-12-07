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
    /* 0x1F8 */ char unk_1F8[0xB84];
    /* 0xD7C */ EnSellnutsActionFunc actionFunc;
    /* 0xD80 */ char unk_D80[0x60];
    /* 0xDE0 */ Path* path;
    /* 0xDE4 */ s32 unk_334; // mm's names, after their offsets there
    /* 0xDE8 */ char unk_DE8[0x4];
    /* 0xDEC */ s16 csId;
    /* 0xDEE */ char unk_DEE[0x4];
    /* 0xDF2 */ u16 unk_342;
    /* 0xDF4 */ s16 unk_344;
    /* 0xDF6 */ char unk_DF6[0x1E];
    /* 0xE14 */ s16 unk_364;
    /* 0xE16 */ s16 unk_366;
    /* 0xE18 */ s16 unk_368;
} EnSellnuts;

void func_80ADC580(EnSellnuts* self, PlayState* play); // 0x32FC34

#ifdef __cplusplus
}
#endif

#endif
