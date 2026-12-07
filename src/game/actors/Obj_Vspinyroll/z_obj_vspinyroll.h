// A spiked log that rolls up and down a wall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Vspinyroll/z_obj_vspinyroll.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_VSPINYROLL_H
#define MM3D_Z_OBJ_VSPINYROLL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjVspinyroll {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x248];
    /* 0x454 */ s32 unk_398;      // mm's name, after its offset there
    /* 0x458 */ Vec3f unk_39C[2]; // likewise
    /* 0x470 */ Vec3f unk_3B4;    // likewise
} ObjVspinyroll;

#ifdef __cplusplus
}
#endif

#endif
