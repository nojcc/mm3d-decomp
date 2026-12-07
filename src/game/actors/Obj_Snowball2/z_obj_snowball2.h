// A small snowball. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Snowball2/z_obj_snowball2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SNOWBALL2_H
#define MM3D_Z_OBJ_SNOWBALL2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjSnowball2;

typedef void (*ObjSnowball2ActionFunc)(struct ObjSnowball2*, PlayState*);

typedef struct ObjSnowball2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ ColliderJntSphElement colliderElements[1];
    /* 0x268 */ ObjSnowball2ActionFunc actionFunc;
    /* 0x26C */ s16 unk_1A8;
    /* 0x26E */ s16 unk_1AA;
    /* 0x270 */ s8 unk_1AC;
    /* 0x271 */ u8 unk_1AD;
    /* 0x272 */ s8 unk_1AE;
    /* 0x273 */ s8 unk_1AF;
    /* 0x274 */ char unk_274[0x4];
    /* 0x278 */ void* model; // func_003B9C2C's
} ObjSnowball2;

extern InitChainEntry sObjSnowball2InitChain[];           // 0x0068BF38, mm's sInitChain
extern struct ColliderJntSphInit sObjSnowball2JntSphInit; // 0x0068BF18, mm's sJntSphInit

void func_80B38E20(ObjSnowball2* self);                  // 0x4EF200
void func_80B39C9C(ObjSnowball2* self, PlayState* play); // 0x582650
void ObjSnowball2_Init(Actor* thisx, PlayState* play);   // 0x488B14

#ifdef __cplusplus
}
#endif

#endif
