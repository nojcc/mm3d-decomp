// The large icicles that fall and can be frozen into. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Bigicicle/z_obj_bigicicle.h, as far as it is used.
#ifndef MM3D_Z_OBJ_BIGICICLE_H
#define MM3D_Z_OBJ_BIGICICLE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjBigicicle;

typedef void (*ObjBigicicleActionFunc)(struct ObjBigicicle*, PlayState*);

#define OBJBIGICLE_GET_SWITCH_FLAG_MASK(thisx) ((thisx)->params & 0xFF)
#define OBJBIGICLE_GET_SWITCH_FLAG(thisx) ((thisx)->params)
#define OBJBIGICLE_GET_FF00(thisx) (((thisx)->params >> 8) & 0xFF)

typedef struct ObjBigicicle {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjBigicicleActionFunc actionFunc;
    /* 0x1FC */ u8 unk_148;
    /* 0x1FD */ u8 unk_149;
    /* 0x1FE */ s16 unk_14A;
    /* 0x200 */ ColliderCylinder collider1;
    /* 0x258 */ ColliderCylinder collider2;
    /* 0x2B0 */ void* models[4]; // MM3D's: func_003B9C2C's models
} ObjBigicicle;                  // size = 0x2C0

void func_80AE939C(ObjBigicicle* self, PlayState* play); // 0x24D0E8
void func_80AE9258(ObjBigicicle* self, PlayState* play); // 0x55701C
void func_80AE9180(ObjBigicicle* self, PlayState* play); // 0x27E0AC
void func_80AE8FD4(ObjBigicicle* self, PlayState* play); // 0x570DF8
void func_80AE9090(ObjBigicicle* self, PlayState* play); // 0x3E7BCC
void func_80AE8DE4(ObjBigicicle* self, PlayState* play); // 0x4DE52C
void FUN_004be0d0(Actor* thisx, PlayState* play);        // 0x4BE0D0, mm's ObjBigicicle_Draw

#ifdef __cplusplus
}
#endif

#endif
