// The Lottery Shop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kujiya/z_en_kujiya.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KUJIYA_H
#define MM3D_Z_EN_KUJIYA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnKujiya {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ s16 timer;
} EnKujiya;

void EnKujiya_SetupWait(EnKujiya* self); // 0x4CB20C

#ifdef __cplusplus
}
#endif

#endif
