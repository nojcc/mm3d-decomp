// The grass patches a scene places in groups. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Grass/z_obj_grass.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_GRASS_H
#define MM3D_Z_OBJ_GRASS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJ_GRASS_NEAREST_ELEM_MAX 20

typedef struct ObjGrassCollider {
    /* 0x00 */ ColliderCylinder collider;
    /* 0x58 */ void* entity; // mm's ObjGrassElement*
} ObjGrassCollider;          // size = 0x5C

typedef struct ObjGrass {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x2804];
    /* 0x29FC */ ObjGrassCollider grassElemColliders[OBJ_GRASS_NEAREST_ELEM_MAX];
    /* 0x312C */ char unk_312C[0x240];
    /* 0x336C */ s16 unk_3288; // mm's name, after its offset there; likewise below
    /* 0x336E */ s16 unk_328A;
    /* 0x3370 */ s16 unk_328C;
    /* 0x3372 */ s16 unk_328E;
    /* 0x3374 */ s16 unk_3290;
} ObjGrass;

extern ColliderCylinderInit sObjGrassCylinderInit; // 0x0068A9E8, mm's sCylinderInit

void ObjGrass_Init(Actor* thisx, PlayState* play); // 0x3DBB54

#ifdef __cplusplus
}
#endif

#endif
