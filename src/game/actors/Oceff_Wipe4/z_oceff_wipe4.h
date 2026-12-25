// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Oceff_Wipe4/z_oceff_wipe4.h, as far as the
// functions in this directory read it. MM3D adds the model and the camera. The profile is at 0x68D26C.
#ifndef MM3D_Z_OCEFF_WIPE4_H
#define MM3D_Z_OCEFF_WIPE4_H

#include "global.h"

typedef struct OceffWipe4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 counter;
    /* 0x1FC */ void* model;
    /* 0x200 */ Camera* camera;
} OceffWipe4; // size = 0x204

#ifdef __cplusplus
extern "C" {
#endif

void FUN_00439e90(Actor* thisx, PlayState* play); // 0x439E90: mm's OceffWipe4_Destroy
void FUN_00489fa4(Actor* thisx, PlayState* play); // 0x489FA4: mm's OceffWipe4_Update

#ifdef __cplusplus
}
#endif

#endif
