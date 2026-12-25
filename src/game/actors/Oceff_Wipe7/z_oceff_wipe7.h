// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Oceff_Wipe7/z_oceff_wipe7.h, as far as the
// functions in this directory read it. MM3D adds the model and the camera. The profile is at 0x68D2CC.
#ifndef MM3D_Z_OCEFF_WIPE7_H
#define MM3D_Z_OCEFF_WIPE7_H

#include "global.h"

typedef struct OceffWipe7 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 counter;
    /* 0x1FC */ void* model;
    /* 0x200 */ Camera* camera;
} OceffWipe7; // size = 0x204

#ifdef __cplusplus
extern "C" {
#endif

void FUN_0043a314(Actor* thisx, PlayState* play); // 0x43A314: mm's OceffWipe7_Destroy
void FUN_0048a63c(Actor* thisx, PlayState* play); // 0x48A63C: mm's OceffWipe7_Update

#ifdef __cplusplus
}
#endif

#endif
