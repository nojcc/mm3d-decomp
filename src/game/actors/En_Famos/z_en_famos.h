// Death Armos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Famos/z_en_famos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FAMOS_H
#define MM3D_Z_EN_FAMOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnFamos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2FE];
    /* 0x4F6 */ s16 debrisTimer; // also counts frames until despawning bom after death
} EnFamos;

#ifdef __cplusplus
}
#endif

#endif
