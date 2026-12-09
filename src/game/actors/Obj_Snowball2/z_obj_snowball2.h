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

#define ENOBJSNOWBALL2_GET_3F(thisx) ((thisx)->params & 0x3F)
#define ENOBJSNOWBALL2_GET_7F00(thisx) (((thisx)->params >> 8) & 0x7F)
// mm's per-frame step at 30 frames a second: 2 / 3 of it, rounded away from zero.
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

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

void func_80B38E20(ObjSnowball2* self);                  // 0x4EF200
void func_80B38EFC(ObjSnowball2* self, PlayState* play); // 0x49446C
void func_80B39108(ObjSnowball2* self, PlayState* play); // 0x494184
void ObjSnowball2_Init(Actor* thisx, PlayState* play);   // 0x488B14
void func_80B39C9C(ObjSnowball2* self, PlayState* play); // 0x582650
void func_80B39FA8(ObjSnowball2* self, PlayState* play); // 0x257BC8
void func_80B3A13C(ObjSnowball2* self, PlayState* play); // 0x578DA0
void func_80B3A500(ObjSnowball2* self, PlayState* play); // 0x212C54
void ObjSnowball2_Update(Actor* thisx, PlayState* play); // 0x4BF274

#ifdef __cplusplus
}
#endif

#endif
