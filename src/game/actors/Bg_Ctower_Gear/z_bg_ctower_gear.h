// The Clock Town clock tower's gears. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ctower_Gear/z_bg_ctower_gear.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_CTOWER_GEAR_H
#define MM3D_Z_BG_CTOWER_GEAR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BgCtowerGear {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model;  // MM3D's
    /* 0x210 */ void* model2; // the organ's (FUN_00500314)
} BgCtowerGear;

void BgCtowerGear_UpdateOrgan(Actor* thisx, PlayState* play); // 0x500364
void FUN_00500314(Actor* thisx, PlayState* play); // 0x500314: mm's BgCtowerGear_DrawOrgan by its use in UpdateOrgan
void FUN_004c7334(Actor* thisx, PlayState* play); // 0x4C7334, mm's BgCtowerGear_Draw

#ifdef __cplusplus
}
#endif

#endif
