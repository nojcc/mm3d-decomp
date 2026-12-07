// The ice block made with Ice Arrows. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_ICEBLOCK_H
#define MM3D_Z_OBJ_ICEBLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjIceBlockUnkStruct2 {
    /* 0x0 */ CollisionPoly* unk_00;
    /* 0x4 */ f32 unk_04;
    /* 0x8 */ s32 unk_08;
    /* 0xC */ f32 unk_0C;
} ObjIceBlockUnkStruct2; // size = 0x10

// Its fields are mm's, 0xBC bytes later.
typedef struct ObjIceblock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x60];
    /* 0x26C */ s32 unk_1B0;
    /* 0x270 */ char unk_270[0x40];
    /* 0x2B0 */ ObjIceBlockUnkStruct2 unk_1F4[5];
} ObjIceblock;

s32 func_80A23D08(ObjIceblock* self, PlayState* play); // 0x46B910
s32 func_80A23F90(ObjIceblock* self, PlayState* play); // 0x48E010

#ifdef __cplusplus
}
#endif

#endif
