// The Swamp Tourist Center's guide. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Shn/z_en_shn.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SHN_H
#define MM3D_Z_EN_SHN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnShn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8F0];
    /* 0xAE8 */ u16 unk_1D8; // mm's name, after its offset there; likewise below
    /* 0xAEA */ char unk_AEA[0x2E];
    /* 0xB18 */ s16 unk_2C8;
    /* 0xB1A */ char unk_B1A[0x22];
    /* 0xB3C */ s32 unk_2EC;
} EnShn;

void func_80AE69E8(EnShn* self, PlayState* play); // 0x52F8B8

#ifdef __cplusplus
}
#endif

#endif
