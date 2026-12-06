// Drifting ice platforms. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Driftice/z_obj_driftice.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_DRIFTICE_H
#define MM3D_Z_OBJ_DRIFTICE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjDriftice {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0xF0];
    /* 0x2FC */ s32 unk_2FC; // mm's unk_24C
} ObjDriftice;

void func_80A671CC(ObjDriftice* self); // 0x313D94

#ifdef __cplusplus
}
#endif

#endif
