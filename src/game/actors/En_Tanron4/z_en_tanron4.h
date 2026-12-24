// A seagull. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tanron4/z_en_tanron4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TANRON4_H
#define MM3D_Z_EN_TANRON4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTanron4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x24];
    /* 0x21C */ SkelAnime skelAnime;
    /* 0x2A8 */ char unk_2A8[0x274];
} EnTanron4; // size = 0x51C

void FUN_0040384c(Actor* thisx, PlayState* play); // 0x40384C, mm's EnTanron4_Destroy

#ifdef __cplusplus
}
#endif

#endif
