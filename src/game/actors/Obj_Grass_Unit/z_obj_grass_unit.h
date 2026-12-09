// Places a pattern of grass in the room's ObjGrass. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Grass_Unit/z_obj_grass_unit.h.
#ifndef MM3D_Z_OBJ_GRASS_UNIT_H
#define MM3D_Z_OBJ_GRASS_UNIT_H

#include "global.h"
#include "game/actors/Obj_Grass/z_obj_grass.h"
#include "game/actors/Obj_Grass_Carry/z_obj_grass_carry.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJGRASSUNIT_GET_DROPTABLE(thisx) (((thisx)->params >> 8) & 0x1F)
#define OBJGRASSUNIT_GET_PATTERN(thisx) ((thisx)->params & 1)

#define ACTOR_OBJ_GRASS 0xB2
#define ACTOR_OBJ_GRASS_CARRY 0xB3

// zeldaret/mm's VecPolar (z64math.h).
typedef struct VecPolar {
    /* 0x0 */ f32 distance;
    /* 0x4 */ s16 angle;
} VecPolar; // size = 0x8

void ObjGrassUnit_Init(Actor* thisx, PlayState* play2); // 0x4A88E8

#ifdef __cplusplus
}
#endif

#endif
