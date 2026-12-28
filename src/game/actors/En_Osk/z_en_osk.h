// Igos du Ikana's and his lackeys' floating heads. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Osk/z_en_osk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OSK_H
#define MM3D_Z_EN_OSK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOsk;

typedef void (*EnOskActionFunc)(struct EnOsk*, PlayState*);

typedef struct EnOsk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x71C];
    /* 0x914 */ EnOskActionFunc actionFunc;
} EnOsk; // size = 0x918

void FUN_003a1f40(Actor* thisx, PlayState* play); // 0x3A1F40, mm's EnOsk_Update

#ifdef __cplusplus
}
#endif

#endif
