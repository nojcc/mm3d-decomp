// A bug from a bottle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Insect/z_en_insect.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_INSECT_H
#define MM3D_Z_EN_INSECT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnInsect {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4AE];
    /* 0x6A6 */ s16 actionTimer;
} EnInsect;

#ifdef __cplusplus
}
#endif

#endif
