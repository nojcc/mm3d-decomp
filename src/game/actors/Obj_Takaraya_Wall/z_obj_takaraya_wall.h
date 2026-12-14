// A wall in the Treasure Chest Shop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Takaraya_Wall/z_obj_takaraya_wall.h, as far as the update reads it.
#ifndef MM3D_Z_OBJ_TAKARAYA_WALL_H
#define MM3D_Z_OBJ_TAKARAYA_WALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjTakarayaWall;

typedef void (*ObjTakarayaWallActionFunc)(struct ObjTakarayaWall*, PlayState*);

typedef struct ObjTakarayaWall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjTakarayaWallActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x160];
    /* 0x35C */ ColliderCylinder columnCollider;
    /* 0x3B4 */ ColliderCylinder rowCollider;
} ObjTakarayaWall;

void ObjTakarayaWall_Update(Actor* thisx, PlayState* play); // 0x4ECB44

#ifdef __cplusplus
}
#endif

#endif
