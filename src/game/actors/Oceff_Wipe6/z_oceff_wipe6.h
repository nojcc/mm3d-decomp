// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Oceff_Wipe6/z_oceff_wipe6.h, as far as the
// functions in this directory read it. MM3D adds the model and the camera. The profile is at 0x68D2AC.
#ifndef MM3D_Z_OCEFF_WIPE6_H
#define MM3D_Z_OCEFF_WIPE6_H

#include "global.h"

typedef struct OceffWipe6 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 counter;
    /* 0x1FC */ void* model;
    /* 0x200 */ Camera* camera;
} OceffWipe6; // size = 0x204

#ifdef __cplusplus
extern "C" {
#endif

void FUN_0043a1a0(Actor* thisx, PlayState* play); // 0x43A1A0: mm's OceffWipe6_Destroy
void FUN_0048a424(Actor* thisx, PlayState* play); // 0x48A424: mm's OceffWipe6_Update

#ifdef __cplusplus
}
#endif

#endif
