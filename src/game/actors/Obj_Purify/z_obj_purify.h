// A cursed object that turns clean once its area is purified. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Purify/z_obj_purify.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_PURIFY_H
#define MM3D_Z_OBJ_PURIFY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjPurify;

typedef void (*ObjPurifyActionFunc)(struct ObjPurify*, PlayState*);

typedef struct ObjPurify {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x208 */ char unk_208[0x4];
    /* 0x20C */ ObjPurifyActionFunc actionFunc;
    /* 0x210 */ u8 gfxIndex;
    /* 0x211 */ char unk_211[0x17];
    /* 0x228 */ f32 unk168[2]; // mm's unk168
} ObjPurify;

void func_80A851C8(Actor* thisx, PlayState* play);          // 0x466DE0
void ObjPurify_DoNothing(ObjPurify* self, PlayState* play); // 0x340230

#ifdef __cplusplus
}
#endif

#endif
