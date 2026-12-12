// A cutscene character. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char03/z_dm_char03.h, as far as FUN_003826d4 (mm's func_80AAB644) reads it.
#ifndef MM3D_Z_DM_CHAR03_H
#define MM3D_Z_DM_CHAR03_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar03;

typedef struct DmChar03 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x92];
    /* 0x28A */ u8 unk_18E; // mm's unk_18E
    /* 0x28B */ char unk_28B[0x1];
    /* 0x28C */ Vec3f offset;
} DmChar03;

void FUN_003826d4(DmChar03* self, PlayState* play); // 0x3826D4

#ifdef __cplusplus
}
#endif

#endif
