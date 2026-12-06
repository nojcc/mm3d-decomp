// Kotake at the potion shop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Trt/z_en_trt.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRT_H
#define MM3D_Z_EN_TRT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTrt {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0xE22];
    /* 0x101A */ s16 blinkTimer;
    /* 0x101C */ s16 eyeTexIndex;
    /* 0x101E */ char unk_101E[0x2C];
    /* 0x104A */ u16 textId;
} EnTrt;

void EnTrt_EndInteraction(PlayState* play, EnTrt* self); // 0x2ED4EC

#ifdef __cplusplus
}
#endif

#endif
