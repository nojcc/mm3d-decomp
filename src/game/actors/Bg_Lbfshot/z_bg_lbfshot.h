// The Rainbow Hookshot Pillar. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Lbfshot/z_bg_lbfshot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_LBFSHOT_H
#define MM3D_Z_BG_LBFSHOT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BgLbfshot {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ void* model; // MM3D's
} BgLbfshot;                 // size = 0x214

void FUN_003f0fbc(Actor* thisx, PlayState* play); // 0x3F0FBC, mm's BgLbfshot_Destroy

#ifdef __cplusplus
}
#endif

#endif
