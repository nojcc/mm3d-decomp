// The sliding shutters of the Pirates' Fortress. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Y2shutter/z_obj_y2shutter.h, as far as the function in this directory reads it.
#ifndef MM3D_Z_OBJ_Y2SHUTTER_H
#define MM3D_Z_OBJ_Y2SHUTTER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjY2shutter {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ s16 openTimer;
    /* 0x20E */ u8 isStationary; // true if the door is neither opening nor closing
    /* 0x20F */ u8 settleTimer;
    /* 0x210 */ void* model; // MM3D's: func_003B9C2C's
} ObjY2shutter;              // size = 0x214

#define OBJY2SHUTTER_GET_TYPE(thisx) (((thisx)->params >> 7) & 1)
#define OBJY2SHUTTER_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

void ObjY2shutter_Init(Actor* thisx, PlayState* play); // 0x489734

#ifdef __cplusplus
}
#endif

#endif
