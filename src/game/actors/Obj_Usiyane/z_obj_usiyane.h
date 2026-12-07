// The barn roof at Romani Ranch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Usiyane/z_obj_usiyane.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_USIYANE_H
#define MM3D_Z_OBJ_USIYANE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjUsiyaneStruct {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ Vec3s unk_18;
    /* 0x1E */ Vec3s unk_1E;
} ObjUsiyaneStruct; // size = 0x24

typedef struct ObjUsiyane {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0xC];
    /* 0x218 */ ObjUsiyaneStruct unk_168[10][4]; // mm's name, after its offset there
    /* 0x7B8 */ char unk_7B8[0x38];
    /* 0x7F0 */ s32 unk_740;
    /* 0x7F4 */ s32 unk_744;
} ObjUsiyane;

#ifdef __cplusplus
}
#endif

#endif
