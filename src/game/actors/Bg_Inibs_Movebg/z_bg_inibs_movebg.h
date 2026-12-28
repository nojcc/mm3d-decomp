// The floor of Twinmold's arena. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Inibs_Movebg/z_bg_inibs_movebg.h, as far as the functions in this directory read it;
// MM3D's layout.
#ifndef MM3D_Z_BG_INIBS_MOVEBG_H
#define MM3D_Z_BG_INIBS_MOVEBG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BgInibsMovebg {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model; // MM3D's: freed with func_0048E654
} BgInibsMovebg;             // size = 0x210, the profile's

void FUN_004b3d18(Actor* thisx, PlayState* play); // 0x4B3D18, mm's BgInibsMovebg_Destroy

#ifdef __cplusplus
}
#endif

#endif
