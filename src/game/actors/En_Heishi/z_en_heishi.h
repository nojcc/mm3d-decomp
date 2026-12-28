// A soldier of Clock Town. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Heishi/z_en_heishi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HEISHI_H
#define MM3D_Z_EN_HEISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnHeishi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x6B4];
    /* 0x938 */ ColliderCylinder colliderCylinder;
    /* 0x990 */ char unk_990[0xC];
} EnHeishi; // size = 0x99C

void FUN_003cf50c(Actor* thisx, PlayState* play); // 0x3CF50C, mm's EnHeishi_Destroy

#ifdef __cplusplus
}
#endif

#endif
