// The ice block an Ice Arrow makes on water. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Ice_Poly/z_obj_ice_poly.h, as far as it is used.
#ifndef MM3D_Z_OBJ_ICE_POLY_H
#define MM3D_Z_OBJ_ICE_POLY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjIcePoly {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ ColliderCylinder colliders1[2];
} ObjIcePoly; // size = 0x2B0 (at least)

#ifdef __cplusplus
}
#endif

#endif
