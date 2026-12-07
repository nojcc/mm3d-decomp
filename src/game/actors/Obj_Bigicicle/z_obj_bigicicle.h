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

#define OBJBIGICLE_GET_SWITCH_FLAG(thisx) ((thisx)->params)

typedef struct ObjBigicicle {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjBigicicleActionFunc actionFunc;
    /* 0x1FC */ u8 unk_148;
    /* 0x1FD */ u8 unk_149;
    /* 0x1FE */ s16 unk_14A;
    /* 0x200 */ ColliderCylinder collider1;
    /* 0x258 */ ColliderCylinder collider2;
} ObjBigicicle; // size = 0x2B0

void func_80AE939C(ObjBigicicle* self, PlayState* play); // 0x24D0E8
void func_80AE9258(ObjBigicicle* self, PlayState* play); // 0x55701C

#ifdef __cplusplus
}
#endif

#endif
