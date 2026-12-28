// The water a bottle pours out. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Aqua/z_obj_aqua.h, as far as it is used.
#ifndef MM3D_Z_OBJ_AQUA_H
#define MM3D_Z_OBJ_AQUA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjAqua;

typedef void (*ObjAquaActionFunc)(struct ObjAqua*, PlayState*);

// MM3D tests two bits where mm tests one.
#define AQUA_GET_TYPE(thisx) ((thisx)->params & 3)
#define AQUA_TYPE_HOT 1

// MM3D's: one of the elements from 0x29C. ObjAqua_Destroy frees the models of the first five.
typedef struct ObjAquaUnk29C {
    /* 0x00 */ void* model;
    /* 0x04 */ char unk_04[0x24];
} ObjAquaUnk29C; // size = 0x28

typedef struct ObjAqua {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ ObjAquaActionFunc actionFunc;
    /* 0x254 */ s16 counter;
    /* 0x256 */ u8 alpha;
    /* 0x258 */ s16 unk_198; // mm's name, after its offset there
    /* 0x25A */ char unk_25A[0x2];
    /* 0x25C */ void* unk_25C; // a model
    /* 0x260 */ void* unk_260[6];
    /* 0x278 */ void* unk_278[6];
    /* 0x290 */ void* unk_290; // freed with FUN_0020b8b8
    /* 0x294 */ char unk_294[0x8];
    /* 0x29C */ ObjAquaUnk29C unk_29C[8];
} ObjAqua;

void func_80ACBDFC(ObjAqua* self, PlayState* play);  // 0x2CF850
void ObjAqua_Destroy(Actor* thisx, PlayState* play); // 0x3B1730
void FUN_00381e14(ObjAqua* self, PlayState* play);   // 0x381E14

#ifdef __cplusplus
}
#endif

#endif
