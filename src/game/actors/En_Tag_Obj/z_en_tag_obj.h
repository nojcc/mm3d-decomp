// The spot that spawns a seahorse. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tag_Obj/z_en_tag_obj.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TAG_OBJ_H
#define MM3D_Z_EN_TAG_OBJ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTagObj {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ s32 hasSpawnedSeahorse;
} EnTagObj; // size = 0x258

void FUN_00402cdc(Actor* thisx, PlayState* play); // 0x402CDC, mm's EnTagObj_Init

#ifdef __cplusplus
}
#endif

#endif
