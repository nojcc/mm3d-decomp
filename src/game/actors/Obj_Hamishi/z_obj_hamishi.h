// The bronze boulder. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hamishi/z_obj_hamishi.h, as far as ObjHamishi_Draw reads it.
#ifndef MM3D_Z_OBJ_HAMISHI_H
#define MM3D_Z_OBJ_HAMISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjHamishi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Model* model;
    /* 0x1FC */ char unk_1FC[0x6A];
    /* 0x266 */ u8 unk_266; // mm's unk_1A2
} ObjHamishi;

void ObjHamishi_Draw(Actor* thisx, PlayState* play); // 0x487838

#ifdef __cplusplus
}
#endif

#endif
