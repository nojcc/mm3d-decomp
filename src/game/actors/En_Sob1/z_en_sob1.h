// The Bomb Shop and Goron shop clerks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sob1/z_en_sob1.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SOB1_H
#define MM3D_Z_EN_SOB1_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSob1;

typedef void (*EnSob1ActionFunc)(struct EnSob1*, PlayState*);

typedef struct EnSob1 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ EnSob1ActionFunc actionFunc;
} EnSob1;

void EnSob1_Walk(EnSob1* self, PlayState* play); // 0x2EAD1C

#ifdef __cplusplus
}
#endif

#endif
