// The updrafts of Stone Tower Temple and the water currents of the Pirates' Fortress. From zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, src/overlays/actors/ovl_Obj_Wind/z_obj_wind.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_OBJ_WIND_H
#define MM3D_Z_OBJ_WIND_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjWind {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 isUnderWater;
    /* 0x1F9 */ char unk_1F9[0x3];
    /* 0x1FC */ void* model; // MM3D's
} ObjWind;                   // size = 0x200

void FUN_003b4b7c(Actor* thisx, PlayState* play); // 0x3B4B7C, mm's ObjWind_Destroy

#ifdef __cplusplus
}
#endif

#endif
