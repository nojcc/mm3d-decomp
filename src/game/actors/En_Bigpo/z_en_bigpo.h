// The Big Poe actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BIGPO_H
#define MM3D_Z_EN_BIGPO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnBigpo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA0];
    /* 0x298 */ Color_RGBA8 mainColor;
} EnBigpo;

void EnBigpo_AdjustPoAlpha(EnBigpo* self, s32 alphaDiff); // 0x2AF040

#ifdef __cplusplus
}
#endif

#endif
