// The water in Honey and Darling's shop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Fu_Mizu/z_bg_fu_mizu.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_FU_MIZU_H
#define MM3D_Z_BG_FU_MIZU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BgFuMizu {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ s16 unk_160; // mm's name, after its offset there
    /* 0x212 */ char unk_212[0x2];
    /* 0x214 */ void* model; // MM3D's
} BgFuMizu;

// Reads the actor's own positions through thisx, its Actor parameter, where mm goes through this->dyna.actor: the
// game reads home.pos.y through the still-live argument register.
void BgFuMizu_Update(Actor* thisx, PlayState* play); // 0x44D56C

#ifdef __cplusplus
}
#endif

#endif
