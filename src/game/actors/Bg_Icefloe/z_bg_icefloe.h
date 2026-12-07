// The ice platform an Ice Arrow makes on water. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Icefloe/z_bg_icefloe.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_ICEFLOE_H
#define MM3D_Z_BG_ICEFLOE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIcefloe;

typedef void (*BgIcefloeActionFunc)(struct BgIcefloe*, PlayState*);

#define NA_SE_EV_ICE_MELT_LEVEL 0x100039A // MM3D's id

typedef struct BgIcefloe {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ BgIcefloeActionFunc actionFunc;
    /* 0x214 */ s16 timer;
} BgIcefloe;

void func_80AC4C34(BgIcefloe* self, PlayState* play); // 0x56DAF8
void func_80AC4D2C(BgIcefloe* self, PlayState* play); // 0x55D858

#ifdef __cplusplus
}
#endif

#endif
