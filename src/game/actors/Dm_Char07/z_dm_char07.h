// The Milk Bar's stage, lights and dishes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char07/z_dm_char07.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR07_H
#define MM3D_Z_DM_CHAR07_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar07;

typedef void (*DmChar07ActionFunc)(struct DmChar07*, PlayState*);

typedef struct DmChar07 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x148];
    /* 0x354 */ DmChar07ActionFunc actionFunc;
    /* 0x358 */ char unk_358[0xD];
    /* 0x365 */ u8 spotlightFlags;
    /* 0x366 */ u8 isStage;
    /* 0x367 */ char unk_367[0x21];
} DmChar07; // size = 0x388

void FUN_0041e69c(Actor* thisx, PlayState* play); // 0x41E69C, mm's DmChar07_Update

#ifdef __cplusplus
}
#endif

#endif
