// A palm tree. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Yasi/z_obj_yasi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_YASI_H
#define MM3D_Z_OBJ_YASI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjYasi {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model; // MM3D's
} ObjYasi;                   // size = 0x210

void FUN_003b4d68(Actor* thisx, PlayState* play); // 0x3B4D68, mm's ObjYasi_Destroy

#ifdef __cplusplus
}
#endif

#endif
