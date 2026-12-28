// The tent-shaped spider web. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Spidertent/z_obj_spidertent.h.
#ifndef MM3D_Z_OBJ_SPIDERTENT_H
#define MM3D_Z_OBJ_SPIDERTENT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjSpidertent;

typedef void (*ObjSpidertentActionFunc)(struct ObjSpidertent*, PlayState*);

typedef struct ObjSpidertent {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderTris collider;
    /* 0x22C */ ColliderTrisElement colliderElements[6];
    /* 0x454 */ Vec3f unk_454;
    /* 0x460 */ f32 unk_460[4];
    /* 0x470 */ u8 unk_470;
    /* 0x471 */ s8 unk_471;
    /* 0x472 */ u8 unk_472; // the web's colour and alpha
    /* 0x473 */ u8 unk_473;
    /* 0x474 */ u8 unk_474;
    /* 0x475 */ u8 unk_475;
    /* 0x476 */ s8 unk_476;
    /* 0x477 */ s8 unk_477;
    /* 0x478 */ ObjSpidertentActionFunc actionFunc;
    /* 0x47C */ struct Model* model; // MM3D's
} ObjSpidertent;

void FUN_004cf3f0(Actor* thisx, PlayState* play); // 0x4CF3F0, mm's ObjSpidertent_Draw

#ifdef __cplusplus
}
#endif

#endif
