// The great fairy's extra. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dy_Extra/z_en_dy_extra.h, as far as EnDyExtra_WaitForTrigger reads it.
#ifndef MM3D_Z_EN_DY_EXTRA_H
#define MM3D_Z_EN_DY_EXTRA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDyExtra;

typedef void (*EnDyExtraActionFunc)(struct EnDyExtra*, PlayState*);

typedef struct EnDyExtra {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnDyExtraActionFunc actionFunc;
    /* 0x1FC */ s16 unk_1FC;
    /* 0x1FE */ s16 trigger;
    /* 0x200 */ s16 timer;
    /* 0x202 */ char unk_202[0x2];
    /* 0x204 */ f32 alphaScale;
} EnDyExtra;

void EnDyExtra_WaitForTrigger(EnDyExtra* self, PlayState* play); // 0x56F448
void EnDyExtra_Fall(EnDyExtra* self, PlayState* play);           // 0x55085C

#ifdef __cplusplus
}
#endif

#endif
