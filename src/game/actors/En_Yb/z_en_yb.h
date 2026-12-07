// Kamaro, the dancing ghost. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Yb/z_en_yb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_YB_H
#define MM3D_Z_EN_YB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnYb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x838];
    /* 0xA30 */ Vec3f shadowPos;
    /* 0xA3C */ char unk_A3C[0x2];
    /* 0xA3E */ s16 animIndex;
    /* 0xA40 */ s16 alpha;
} EnYb;

#ifdef __cplusplus
}
#endif

#endif
