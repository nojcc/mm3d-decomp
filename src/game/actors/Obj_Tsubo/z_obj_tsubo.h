// Pots. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Tsubo/z_obj_tsubo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_TSUBO_H
#define MM3D_Z_OBJ_TSUBO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjTsubo;

typedef void (*ObjTsuboActionFunc)(struct ObjTsubo*, PlayState*);

typedef struct ObjTsubo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjTsuboActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x5C];
    /* 0x258 */ s8 unk_258; // mm's unk_195
} ObjTsubo;

void ObjTsubo_Draw(Actor* thisx, PlayState* play);   // 0x4391FC
void func_809289E4(ObjTsubo* self, PlayState* play); // 0x527D74

#ifdef __cplusplus
}
#endif

#endif
