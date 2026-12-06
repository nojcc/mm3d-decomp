// The frog choir’s frogs. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Minifrog/z_en_minifrog.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MINIFROG_H
#define MM3D_Z_EN_MINIFROG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnMinifrog {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xAA0];
    /* 0xC98 */ struct EnMinifrog* frog;
} EnMinifrog;

#ifdef __cplusplus
}
#endif

#endif
