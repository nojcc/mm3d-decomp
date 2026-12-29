// A cutscene character. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char03/z_dm_char03.h, as far as FUN_003826d4 (mm's func_80AAB644) reads it.
#ifndef MM3D_Z_DM_CHAR03_H
#define MM3D_Z_DM_CHAR03_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar03;

typedef void (*DmChar03ActionFunc)(struct DmChar03*, PlayState*);

typedef struct DmChar03 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ DmChar03ActionFunc actionFunc;
    /* 0x288 */ char unk_288[0x2];
    /* 0x28A */ u8 unk_18E; // mm's unk_18E
    /* 0x28B */ u8 objectSlot;
    /* 0x28C */ Vec3f offset;
    /* 0x298 */ void* unk_298; // MM3D's model of the mask (FUN_002041bc frees it)
} DmChar03;

void FUN_0038265c(DmChar03* self, PlayState* play); // 0x38265C mm's func_80AAB5F8
void FUN_003b921c(PlayState* play, DmChar03* self); // 0x3B921C mm's func_80AABA84
void FUN_003826d4(DmChar03* self, PlayState* play); // 0x3826D4 mm's func_80AAB644

#ifdef __cplusplus
}
#endif

#endif
