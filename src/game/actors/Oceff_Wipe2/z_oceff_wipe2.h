// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Oceff_Wipe2/z_oceff_wipe2.h, as far as the
// functions in this directory read it. MM3D adds the model and the camera. The profile is at 0x68D22C.
#ifndef MM3D_Z_OCEFF_WIPE2_H
#define MM3D_Z_OCEFF_WIPE2_H

#include "global.h"

typedef struct OceffWipe2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 timer;
    /* 0x1FC */ void* model;
    /* 0x200 */ Camera* camera;
} OceffWipe2; // size = 0x204

#ifdef __cplusplus
extern "C" {
#endif

void FUN_00439c98(Actor* thisx, PlayState* play); // 0x439C98: mm's OceffWipe2_Destroy
void FUN_00489d3c(Actor* thisx, PlayState* play); // 0x489D3C: mm's OceffWipe2_Update

#ifdef __cplusplus
}
#endif

#endif
