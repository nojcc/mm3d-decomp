// The Carnivorous Lily Pad. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Raf/z_en_raf.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAF_H
#define MM3D_Z_EN_RAF_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnRaf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ Unk63A514 skelAnime;
    /* 0x26C */ char unk_26C[0x698];
    /* 0x904 */ f32 animEndFrame;
} EnRaf;

void EnRaf_ChangeAnim(EnRaf* self, s32 animIndex); // 0x2F6394

#ifdef __cplusplus
}
#endif

#endif
