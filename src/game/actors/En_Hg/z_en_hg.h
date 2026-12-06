// Pamela's father, the Gibdo man actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hg/z_en_hg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HG_H
#define MM3D_Z_EN_HG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnHg {
    /* 0x000 */ Actor actor;
} EnHg; // size = 0x1F8 (at least)

void EnHg_SetupChasePlayer(EnHg* self); // 0x45A06C

#ifdef __cplusplus
}
#endif

#endif
