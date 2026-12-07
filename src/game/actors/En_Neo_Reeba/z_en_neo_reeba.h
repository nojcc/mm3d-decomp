// The Leevers of Termina Field's sand. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Neo_Reeba/z_en_neo_reeba.h, as far as it is used.
#ifndef MM3D_Z_EN_NEO_REEBA_H
#define MM3D_Z_EN_NEO_REEBA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnNeoReeba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x474];
    /* 0x66C */ f32 sinkRiseRate;
} EnNeoReeba;

void EnNeoReeba_SetupWaitUnderground(EnNeoReeba* self);  // 0x4DA88C
void EnNeoReeba_Sink(EnNeoReeba* self, PlayState* play); // 0x363724

#ifdef __cplusplus
}
#endif

#endif
