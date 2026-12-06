// A cutscene and dialogue tag. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Tag/z_dm_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_TAG_H
#define MM3D_Z_DM_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DmTag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x44];
    /* 0x23C */ u16 unk_23C; // mm's unk_18C
} DmTag;

#ifdef __cplusplus
}
#endif

#endif
