// The rising grate in the Pirates’ Fortress. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Kzsaku/z_obj_kzsaku.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_KZSAKU_H
#define MM3D_Z_OBJ_KZSAKU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjKzsaku;

typedef void (*ObjKzsakuActionFunc)(struct ObjKzsaku*, PlayState*);

typedef struct ObjKzsaku {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model; // MM3D's
    /* 0x210 */ ObjKzsakuActionFunc actionFunc;
    /* 0x214 */ f32 raisedAmount;
    /* 0x218 */ s32 switchFlag;
    /* 0x21C */ s16 timer;
} ObjKzsaku;

void ObjKzsaku_Rise(ObjKzsaku* self, PlayState* play); // 0x32DF0C

#ifdef __cplusplus
}
#endif

#endif
