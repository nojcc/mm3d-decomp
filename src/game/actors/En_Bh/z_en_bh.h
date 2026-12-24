// The brown bird on the moon. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bh/z_en_bh.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BH_H
#define MM3D_Z_EN_BH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnBh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x224];
} EnBh; // size = 0x4AC

void FUN_002db72c(Actor* thisx, PlayState* play); // 0x2DB72C, mm's EnBh_Destroy

#ifdef __cplusplus
}
#endif

#endif
