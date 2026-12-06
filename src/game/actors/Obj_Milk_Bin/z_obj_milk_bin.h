// Romani Ranch's milk can. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Milk_Bin/z_obj_milk_bin.h; its fields at MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_OBJ_MILK_BIN_H
#define MM3D_Z_OBJ_MILK_BIN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjMilkBin {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_144[0x4];
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ s32 disableDraw;
    /* 0x258 */ s32 type;
    /* 0x25C */ void* unk_25C; // func_003B9C2C's, MM3D's
} ObjMilkBin;

typedef enum {
    /* 0 */ OBJ_MILK_BIN_TYPE_DEFAULT,
    /* 1 */ OBJ_MILK_BIN_TYPE_1, // kills itself from the night of the second day once the aliens are defended against
    /* 2 */ OBJ_MILK_BIN_TYPE_2  // disables drawing and collision
} ObjMilkBinType;

#ifdef __cplusplus
}
#endif

#endif
