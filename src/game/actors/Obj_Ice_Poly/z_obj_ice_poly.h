// A large block of meltable ice. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Ice_Poly/z_obj_ice_poly.h, as far as it is used.
#ifndef MM3D_Z_OBJ_ICE_POLY_H
#define MM3D_Z_OBJ_ICE_POLY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjIcePoly;

typedef void (*ObjIcePolyActionFunc)(struct ObjIcePoly*, PlayState*);

typedef struct ObjIcePoly {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjIcePolyActionFunc actionFunc;
    /* 0x1FC */ u8 unk_148; // mm's names, after their offsets there
    /* 0x1FD */ u8 switchFlag;
    /* 0x1FE */ s16 unk_14A;
    /* 0x200 */ ColliderCylinder colliders1[2];
    /* 0x2B0 */ ColliderCylinder colliders2[2];
    // MM3D's: Init keeps shape.rot.z's starting value in unk_360; model is func_003B9C2C's.
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ void* model;
} ObjIcePoly; // size = 0x368 (at least)

#define OBJICEPOLY_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0xFF)
#define OBJICEPOLY_GET_SCALE(thisx) (((thisx)->params) & 0xFF)
#define OBJICEPOLY_SWITCH_FLAG_NONE 0xFF

#define WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE PACK_WEEKEVENTREG_FLAG(33, 0x80)

void ObjIcePoly_Init(Actor* thisx, PlayState* play);    // 0x465C6C
void func_80931A38(ObjIcePoly* self, PlayState* play);  // 0x570634
void ObjIcePoly_Destroy(Actor* thisx, PlayState* play); // 0x465EBC
void FUN_00381e64(ObjIcePoly* self, PlayState* play);   // 0x381E64

#ifdef __cplusplus
}
#endif

#endif
