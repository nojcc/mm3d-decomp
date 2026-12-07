// A seahorse. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ot/z_en_ot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OT_H
#define MM3D_Z_EN_OT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SEAHORSE_PARAMS(type, pathIndex, switchFlag) \
    (((pathIndex) & 0x7F) | (((switchFlag) & 0x7F) << 7) | (((type) & 3) << 0xE))

typedef enum SeahorseType {
    /* 0 */ SEAHORSE_TYPE_0,
    /* 1 */ SEAHORSE_TYPE_1,
    /* 2 */ SEAHORSE_TYPE_2
} SeahorseType;

#ifdef __cplusplus
}
#endif

#endif
