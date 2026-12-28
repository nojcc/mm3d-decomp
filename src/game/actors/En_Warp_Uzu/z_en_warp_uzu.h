// The Pirates' Fortress telescope. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Warp_Uzu/z_en_warp_uzu.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WARP_UZU_H
#define MM3D_Z_EN_WARP_UZU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWarpUzu;

typedef void (*EnWarpUzuActionFunc)(struct EnWarpUzu*, PlayState*);

typedef struct EnWarpUzu {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnWarpUzuActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ void* model; // freed by the destroy function
} EnWarpUzu;                 // size = 0x258

void FUN_00433550(Actor* thisx, PlayState* play); // 0x433550, mm's EnWarpUzu_Destroy

#ifdef __cplusplus
}
#endif

#endif
