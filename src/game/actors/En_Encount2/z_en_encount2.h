// The Majora balloon. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Encount2/z_en_encount2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ENCOUNT2_H
#define MM3D_Z_EN_ENCOUNT2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnEncount2;

typedef void (*EnEncount2ActionFunc)(struct EnEncount2*, PlayState*);

typedef struct EnEncount2 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ EnEncount2ActionFunc actionFunc;
    /* 0x210 */ s16 deathTimer;
    /* 0x212 */ s16 isPopped;
    /* 0x214 */ s16 switchFlag;
    /* 0x218 */ f32 scale;
    /* 0x21C */ f32 oscillationAngle;
    /* 0x220 */ ColliderJntSph collider;
} EnEncount2;

void EnEncount2_Popped(EnEncount2* self, PlayState* play); // 0x24C974

#ifdef __cplusplus
}
#endif

#endif
