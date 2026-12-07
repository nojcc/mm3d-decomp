// The Eeno, a snowman that throws snowballs. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Snowman/z_en_snowman.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SNOWMAN_H
#define MM3D_Z_EN_SNOWMAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnSnowman {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5E0];
    /* 0x7D8 */ f32 eenoScale;
} EnSnowman;

#ifdef __cplusplus
}
#endif

#endif
