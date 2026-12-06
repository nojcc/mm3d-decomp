// Takkuri, the bird that steals items. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_THIEFBIRD_H
#define MM3D_Z_EN_THIEFBIRD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnThiefbird {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} EnThiefbird;

#ifdef __cplusplus
}
#endif

#endif
