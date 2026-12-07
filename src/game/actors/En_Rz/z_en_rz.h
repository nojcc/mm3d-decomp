// Judo and Marilla, the Rosa sisters. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rz/z_en_rz.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RZ_H
#define MM3D_Z_EN_RZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnRz {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x844];
    /* 0xA3C */ Vec3f shadowPos;
    /* 0xA48 */ char unk_A48[0x2];
    /* 0xA4A */ u16 animIndex;
} EnRz;

#define EN_RZ_ANIM_LINK_DANCE 10

#ifdef __cplusplus
}
#endif

#endif
