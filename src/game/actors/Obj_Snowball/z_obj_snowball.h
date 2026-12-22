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

struct ObjSnowball;

typedef void (*ObjSnowballActionFunc)(struct ObjSnowball*, PlayState*);

typedef struct ObjSnowball {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x70];
    /* 0x268 */ ObjSnowballActionFunc actionFunc; // mm's 0x1A4
    /* 0x26C */ char unk_26C[0x69];
    /* 0x2D5 */ s8 unk_211;  // mm's names, after their offsets there
    /* 0x2D6 */ s8 unk_2D6;  // MM3D's; ObjSnowball_Update draws no shadow while it is set
    /* 0x2D8 */ void* model; // MM3D's
} ObjSnowball;               // size = 0x2DC (at least)

void func_80B04350(ObjSnowball* self, PlayState* play); // 0x581964
void ObjSnowball_Update(Actor* thisx, PlayState* play); // 0x4AA1A0

#ifdef __cplusplus
}
#endif

#endif
