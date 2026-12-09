// Grass that the player is holding (spawned by Obj_Grass). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Grass_Carry/z_obj_grass_carry.h.
#ifndef MM3D_Z_OBJ_GRASS_CARRY_H
#define MM3D_Z_OBJ_GRASS_CARRY_H

#include "global.h"
#include "game/actors/Obj_Grass/z_obj_grass.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjGrassCarry;

typedef void (*ObjGrassCarryActionFunc)(struct ObjGrassCarry*, PlayState*);

typedef struct ObjGrassCarry {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ ObjGrass* grassManager;
    /* 0x254 */ ObjGrassElement* grassElem;
    /* 0x258 */ s16 dropTable;
    /* 0x25A */ s16 fallTimer;
    /* 0x25C */ ObjGrassCarryActionFunc actionFunc;
    /* 0x260 */ void* model; // MM3D's: func_003B9C2C's
} ObjGrassCarry;             // size = 0x264

void ObjGrassCarry_Init(Actor* thisx, PlayState* play);                     // 0x4BE750
void ObjGrassCarry_Destroy(Actor* thisx, PlayState* play);                  // 0x4BE7BC
void ObjGrassCarry_Update(Actor* thisx, PlayState* play);                   // 0x4DBE68
void ObjGrassCarry_Draw(Actor* thisx, PlayState* play);                     // 0x4DBE40
void ObjGrassCarry_AwaitSpawnManager(ObjGrassCarry* self, PlayState* play); // 0x384858
void FUN_003444a8(ObjGrassCarry* self);                                     // 0x3444A8
void ObjGrassCarry_Idle(ObjGrassCarry* self, PlayState* play);              // 0x25B730
void ObjGrassCarry_Main(ObjGrassCarry* self, PlayState* play);              // 0x58DD54
void ObjGrassCarry_LiftedUp(ObjGrassCarry* self, PlayState* play);          // 0x257D34
void ObjGrassCarry_Fall(ObjGrassCarry* self, PlayState* play);              // 0x579990

#ifdef __cplusplus
}
#endif

#endif
