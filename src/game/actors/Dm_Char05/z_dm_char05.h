// The masks seen in cutscenes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char05/z_dm_char05.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR05_H
#define MM3D_Z_DM_CHAR05_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DmChar05 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x96];
    /* 0x28E */ u8 unk_18E; // mm's names, after their offsets there
    /* 0x28F */ char unk_28F[0x1];
    /* 0x290 */ Vec3f unk_190;
} DmChar05;

#ifdef __cplusplus
}
#endif

#endif
