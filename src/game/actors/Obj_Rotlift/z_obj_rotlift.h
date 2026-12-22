// The rotating platforms with Deku Flowers in Woodfall Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Rotlift/z_obj_rotlift.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_ROTLIFT_H
#define MM3D_Z_OBJ_ROTLIFT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJROTLIFT_GET_TYPE(thisx) ((thisx)->params & 1)

typedef enum ObjRotliftType {
    /* 0 */ OBJROTLIFT_TYPE_PLATFORMS,
    /* 1 */ OBJROTLIFT_TYPE_SPIKES
} ObjRotliftType;

typedef struct ObjRotlift {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ DynaPolyActor* dekuFlowers[2]; // ObjEtcetera
    /* 0x214 */ void* model;                   // MM3D's
} ObjRotlift;

#ifdef __cplusplus
}
#endif

#endif
