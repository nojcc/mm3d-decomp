// The Goron Shrine's Gorons and the Goron Village bomb shop's. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_S_Goro/z_en_s_goro.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_S_GORO_H
#define MM3D_Z_EN_S_GORO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSGoro;

typedef void (*EnSGoroActionFunc)(struct EnSGoro*, PlayState*);

typedef struct EnSGoro {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ EnSGoroActionFunc actionFunc;
    /* 0x480 */ char unk_480[0x858];
    /* 0xCD8 */ u16 textId;
} EnSGoro;

void EnSGoro_ShopGoron_Talk(EnSGoro* self, PlayState* play); // 0x29ADF0

#ifdef __cplusplus
}
#endif

#endif
