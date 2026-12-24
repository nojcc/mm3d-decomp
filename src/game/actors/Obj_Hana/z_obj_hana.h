// The orange flower of the graveyard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hana/z_obj_hana.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_HANA_H
#define MM3D_Z_OBJ_HANA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjHana {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model; // MM3D's
} ObjHana;                   // size = 0x1FC

void FUN_003b31f4(Actor* thisx, PlayState* play); // 0x3B31F4, mm's ObjHana_Destroy

#ifdef __cplusplus
}
#endif

#endif
