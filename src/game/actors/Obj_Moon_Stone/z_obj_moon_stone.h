// The Moon's Tear. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Moon_Stone/z_obj_moon_stone.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_MOON_STONE_H
#define MM3D_Z_OBJ_MOON_STONE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjMoonStone {
    /* 0x000 */ Actor actor;
} ObjMoonStone; // size = 0x1F8 (at least)

void func_80C0662C(ObjMoonStone* self); // 0x4FE3F0

#ifdef __cplusplus
}
#endif

#endif
