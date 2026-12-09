// An arrow (or a Deku bubble). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Arrow/z_en_arrow.h, as far as the arrow effects (Arrow_Fire) read it. MM3D's unk_260
// and unk_261 are at 0x510 and 0x511 (mm's 0x260 and 0x261).
#ifndef MM3D_Z_EN_ARROW_H
#define MM3D_Z_EN_ARROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnArrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x318];
    /* 0x510 */ u8 unk_260; // timer in OoT
    /* 0x511 */ u8 unk_261; // hitFlags in OoT
} EnArrow;

#ifdef __cplusplus
}
#endif

#endif
