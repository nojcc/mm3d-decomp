// A ring of fire. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Fireshield/z_obj_fireshield.h, as far as func_80A4CC54 reads it.
#ifndef MM3D_Z_OBJ_FIRESHIELD_H
#define MM3D_Z_OBJ_FIRESHIELD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjFireshield;

typedef void (*ObjFireshieldActionFunc)(struct ObjFireshield*, PlayState*);

#define OBJFIRESHIELD_GET_FLAGS(thisx) ((thisx)->params & 0x7F)

typedef struct ObjFireshield {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ ObjFireshieldActionFunc actionFunc;
    /* 0x254 */ s32 timer;
} ObjFireshield;

void func_80A4CC54(ObjFireshield* self);                  // 0x4ED8DC
void func_80A4CCBC(ObjFireshield* self, PlayState* play); // 0x4E70BC
void FUN_0046b834(ObjFireshield* self, PlayState* play);  // 0x46B834: mm's func_80A4CD28, an empty function

extern s32 D_80A4D884[]; // 0x007AB9D8
extern s32 D_80A4D894[]; // 0x007AB9E8

#ifdef __cplusplus
}
#endif

#endif
