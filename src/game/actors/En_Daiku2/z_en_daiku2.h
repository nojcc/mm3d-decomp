// A carpenter at the Clock Town construction site. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DAIKU2_H
#define MM3D_Z_EN_DAIKU2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "game/actors/En_Bom/z_en_bom.h"

typedef struct EnDaiku2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x99C];
    /* 0xB94 */ s16 switchFlag;
} EnDaiku2;

#ifdef __cplusplus
}
#endif

#endif
