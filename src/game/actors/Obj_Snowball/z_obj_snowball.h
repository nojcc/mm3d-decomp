// The large snowball actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Snowball/z_obj_snowball.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SNOWBALL_H
#define MM3D_Z_OBJ_SNOWBALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJSNOWBALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x3F)
#define OBJSNOWBALL_GET_7F00(thisx) (((thisx)->params >> 8) & 0x7F)

typedef struct ObjSnowball {
    /* 0x000 */ Actor actor;
} ObjSnowball; // size = 0x148 (at least)

#ifdef __cplusplus
}
#endif

#endif
