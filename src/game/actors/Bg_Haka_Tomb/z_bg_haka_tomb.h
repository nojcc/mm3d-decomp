// Flat’s tomb in the Ikana Graveyard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Haka_Tomb/z_bg_haka_tomb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_HAKA_TOMB_H
#define MM3D_Z_BG_HAKA_TOMB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgHakaTomb;

typedef void (*BgHakaTombActionFunc)(struct BgHakaTomb*, PlayState*);

typedef struct BgHakaTomb {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgHakaTombActionFunc actionFunc;
    /* 0x210 */ s16 csIdList[1];
    /* 0x212 */ char unk_212[0x2];
    /* 0x214 */ void* model; // MM3D's: func_003B9C2C's model
} BgHakaTomb;

void BgHakaTomb_DoNothing(BgHakaTomb* self, PlayState* play); // 0x51731C
void func_80BD6768(BgHakaTomb* self, PlayState* play);        // 0x248B0C

#ifdef __cplusplus
}
#endif

#endif
