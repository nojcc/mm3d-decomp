// The pirates' boat in Great Bay. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Boat/z_obj_boat.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_BOAT_H
#define MM3D_Z_OBJ_BOAT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjBoat {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ u8 curPointIndex;
    /* 0x20D */ s8 direction;
    /* 0x20E */ u8 lastPointIndex;
    /* 0x20F */ union {
        u8 timer;
        u8 cueId;
    };
    /* 0x210 */ s16 angle;
    /* 0x212 */ char unk_212[1];
    /* 0x213 */ u8 maxPointIndex;
    /* 0x214 */ Vec3s* pathPoints;
    /* 0x218 */ void* model; // MM3D's
} ObjBoat;

#define OBJBOAT_GET_PATH_INDEX(thisx) (((thisx)->params >> 7) & 0x1F)

#define NA_SE_EV_PIRATE_SHIP 0x10003AA // SFX_FLAG folded in

#ifdef __cplusplus
}
#endif

#endif
