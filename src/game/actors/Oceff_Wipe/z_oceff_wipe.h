// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Oceff_Wipe/z_oceff_wipe.h, as far as the
// functions in this directory read it. MM3D adds the model and the camera. The profile is at 0x68D20C.
#ifndef MM3D_Z_OCEFF_WIPE_H
#define MM3D_Z_OCEFF_WIPE_H

#include "global.h"

typedef struct OceffWipe {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 counter;
    /* 0x1FC */ void* model;
    /* 0x200 */ Camera* camera;
} OceffWipe; // size = 0x204

#ifdef __cplusplus
extern "C" {
#endif

void FUN_0040c1c0(Actor* thisx, PlayState* play); // 0x40C1C0: mm's OceffWipe_Destroy
void FUN_00468130(Actor* thisx, PlayState* play); // 0x468130: mm's OceffWipe_Update

#ifdef __cplusplus
}
#endif

#endif
