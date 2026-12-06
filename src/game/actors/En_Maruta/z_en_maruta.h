// The training log actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Maruta/z_en_maruta.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MARUTA_H
#define MM3D_Z_EN_MARUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMaruta;

typedef void (*EnMarutaActionFunc)(struct EnMaruta*, PlayState*);

typedef struct EnMaruta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMarutaActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0xE2];
    /* 0x2DE */ s16 timer;
} EnMaruta;

void EnMaruta_InPositionWhole(EnMaruta* self, PlayState* play); // 0x2E41C8

#ifdef __cplusplus
}
#endif

#endif
