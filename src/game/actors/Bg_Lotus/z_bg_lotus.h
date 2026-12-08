// The lily pad. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Lotus/z_bg_lotus.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_LOTUS_H
#define MM3D_Z_BG_LOTUS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgLotus;

typedef void (*BgLotusActionFunc)(struct BgLotus*, PlayState*);

typedef struct BgLotus {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgLotusActionFunc actionFunc;
    /* 0x210 */ f32 unk160; // mm's names, after their offsets there
    /* 0x214 */ u8 unk164;
    /* 0x216 */ s16 unk166;
    /* 0x218 */ s16 unk168;
    /* 0x21C */ void* model; // MM3D's: func_003B9C2C's
} BgLotus;

extern InitChainEntry sBgLotusInitChain[]; // 0x0065E020, mm's sInitChain

void func_80AD68DC(BgLotus* self, PlayState* play); // 0x56C5A0
void func_80AD6A88(BgLotus* self, PlayState* play); // 0x556374
void func_80AD6B68(BgLotus* self, PlayState* play); // 0x379820
void BgLotus_Update(Actor* thisx, PlayState* play); // 0x3F1024
void BgLotus_Draw(Actor* thisx, PlayState* play);   // 0x3F0FE4

#ifdef __cplusplus
}
#endif

#endif
