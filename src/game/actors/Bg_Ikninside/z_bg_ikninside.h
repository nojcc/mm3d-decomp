// Ikana Castle’s inside rooms. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikninside/z_bg_ikninside.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKNINSIDE_H
#define MM3D_Z_BG_IKNINSIDE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkninside;

typedef void (*BgIkninsideActionFunc)(struct BgIkninside*, PlayState*);

typedef struct BgIkninside {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x208 */ char unk_208[0xB8];
    /* 0x2C0 */ BgIkninsideActionFunc actionFunc;
} BgIkninside;

void func_80C07220(BgIkninside* self, PlayState* play); // 0x581624

#ifdef __cplusplus
}
#endif

#endif
