// Butler's son, the Deku in the Swamp Spider House actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Nnh/z_en_nnh.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NNH_H
#define MM3D_Z_EN_NNH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnNnh {
    /* 0x000 */ Actor actor;
} EnNnh; // size = 0x148 (at least)

void EnNnh_SetupWaitForDialogue(EnNnh* self); // 0x4804A4

#ifdef __cplusplus
}
#endif

#endif
