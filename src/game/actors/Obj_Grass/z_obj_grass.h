// The grass patches a scene places in groups. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Grass/z_obj_grass.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_GRASS_H
#define MM3D_Z_OBJ_GRASS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJ_GRASS_NEAREST_ELEM_MAX 20
#define OBJ_GRASS_GROUP_ELEM_COUNT_MAX 12

#define OBJ_GRASS_ELEM_REMOVED 4
#define OBJ_GRASS_ELEM_UNDERWATER 8

struct ObjGrassCarry;

typedef struct ObjGrassElement {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ s16 rotY;
    /* 0x0E */ s8 dropTable;
    /* 0x0F */ u8 flags; // OBJ_GRASS_ELEM_*
    /* 0x10 */ u8 alpha;
} ObjGrassElement; // size = 0x14

typedef struct ObjGrassGroup {
    /* 0x00 */ Vec3f homePos;
    /* 0x0C */ ObjGrassElement elements[OBJ_GRASS_GROUP_ELEM_COUNT_MAX];
    /* 0xFC */ s16 count;
    /* 0xFE */ u8 flags;
    /* 0xFF */ u8 unk_FF; // MM3D's: ObjGrassUnit_Init sets it to 10
} ObjGrassGroup;          // size = 0x100

typedef struct ObjGrassCollider {
    /* 0x00 */ ColliderCylinder collider;
    /* 0x58 */ void* entity; // mm's ObjGrassElement*
} ObjGrassCollider;          // size = 0x5C

typedef struct ObjGrass {
    /* 0x0000 */ Actor actor;
    /* 0x1F8 */ ObjGrassGroup grassGroups[40];
    /* 0x29F8 */ s16 activeGrassGroups;
    /* 0x29FA */ char unk_29FA[0x2];
    /* 0x29FC */ ObjGrassCollider grassElemColliders[OBJ_GRASS_NEAREST_ELEM_MAX];
    /* 0x312C */ char unk_312C[0x240];
    /* 0x336C */ s16 unk_3288; // mm's name, after its offset there; likewise below
    /* 0x336E */ s16 unk_328A;
    /* 0x3370 */ s16 unk_328C;
    /* 0x3372 */ s16 unk_328E;
    /* 0x3374 */ s16 unk_3290;
    /* 0x3376 */ s16 activeGrassCarry;
    /* 0x3378 */ ObjGrassElement* carryGrassElem;
    /* 0x337C */ struct ObjGrassCarry* grassCarry[2];
} ObjGrass;

extern ColliderCylinderInit sObjGrassCylinderInit; // 0x0068A9E8, mm's sCylinderInit

void ObjGrass_Init(Actor* thisx, PlayState* play); // 0x3DBB54

#ifdef __cplusplus
}
#endif

#endif
