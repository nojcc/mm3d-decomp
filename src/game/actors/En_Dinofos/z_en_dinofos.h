// The Dinolfos actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DINOFOS_H
#define MM3D_Z_EN_DINOFOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnDinofos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} EnDinofos;

void EnDinofos_ChooseAction(EnDinofos* self, PlayState* play); // 0x376E60

#ifdef __cplusplus
}
#endif

#endif
