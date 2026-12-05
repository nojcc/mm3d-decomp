// The Goron switch actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Hakugin_Switch/z_bg_hakugin_switch.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_HAKUGIN_SWITCH_H
#define MM3D_Z_BG_HAKUGIN_SWITCH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BgHakuginSwitch {
    /* 0x000 */ DynaPolyActor dyna;
} BgHakuginSwitch; // size = 0x148 (at least)

void func_80B16244(BgHakuginSwitch* self, PlayState* play); // 0x4468B0

#ifdef __cplusplus
}
#endif

#endif
