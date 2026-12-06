// Kotake, flying in the Southern Swamp. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Trt2/z_en_trt2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRT2_H
#define MM3D_Z_EN_TRT2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTrt2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xDF0];
    /* 0xFE8 */ u16 unk_FE8; // mm's unk_3A8
    /* 0xFEA */ char unk_FEA[0x8];
    /* 0xFF2 */ s16 unk_FF2; // mm's unk_3B2
} EnTrt2;

#ifdef __cplusplus
}
#endif

#endif
