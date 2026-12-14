// The Stock Pot Inn's bell. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Bell/z_obj_bell.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_BELL_H
#define MM3D_Z_OBJ_BELL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjBell {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char pad_20C[0xC];
    /* 0x218 */ ColliderTris colliderTris;
    /* 0x238 */ char unk_238[0x3C];
    /* 0x274 */ ColliderSphere collider2;
    /* 0x2DC */ s16 unk_20C; // mm's names, after their offsets there
    /* 0x2DE */ s16 unk_20E;
    /* 0x2E0 */ s16 unk_210;
    /* 0x2E2 */ s16 unk_212;
    /* 0x2E4 */ s16 unk_214;
    /* 0x2E6 */ char unk_216[0x6];
    /* 0x2EC */ f32 unk_21C;
    /* 0x2F0 */ f32 unk_220;
    /* 0x2F4 */ char unk_2F4[0xB8];
    /* 0x3AC */ void* model;
} ObjBell;

s32 func_80A35510(ObjBell* self, s32 arg1); // 0x29CC68

#ifdef __cplusplus
}
#endif

#endif
