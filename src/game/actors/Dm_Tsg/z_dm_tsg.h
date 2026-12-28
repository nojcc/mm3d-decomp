// The masks that scroll by as Link falls in the intro. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Tsg/z_dm_tsg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_TSG_H
#define MM3D_Z_DM_TSG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DMTSG_UNK_SIZE 100 // mm's

// MM3D's offsets.
typedef struct DmTsg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* unk_1FC[DMTSG_UNK_SIZE]; // MM3D's models
} DmTsg;

void FUN_0031b394(Actor* thisx, PlayState* play); // 0x31B394, mm's DmTsg_Destroy

#ifdef __cplusplus
}
#endif

#endif
