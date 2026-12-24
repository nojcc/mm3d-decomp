// The pillars of water in the Giants' Chamber. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Statue/z_dm_statue.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_STATUE_H
#define MM3D_Z_DM_STATUE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DmStatue {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ void* model; // MM3D's
} DmStatue;                  // size = 0x258

void FUN_003c8200(Actor* thisx, PlayState* play); // 0x3C8200, mm's DmStatue_Destroy

#ifdef __cplusplus
}
#endif

#endif
