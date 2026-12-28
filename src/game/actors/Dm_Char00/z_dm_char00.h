// Tatl and Tael in cutscenes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char00/z_dm_char00.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR00_H
#define MM3D_Z_DM_CHAR00_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar00;

typedef void (*DmChar00ActionFunc)(struct DmChar00*, PlayState*);

// MM3D's offsets.
typedef struct DmChar00 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x2BC];
    /* 0x540 */ DmChar00ActionFunc actionFunc;
    /* 0x544 */ char unk_544[0x20];
    /* 0x564 */ u8 cueId;
    /* 0x565 */ u8 animIndex;
} DmChar00;

// Some of mm's animation indices (z_dm_char00.c).
typedef enum DmChar00Animation {
    /* 0x2A */ DMCHAR00_ANIM_42 = 42,
    /* 0x2B */ DMCHAR00_ANIM_43,
    /* 0x2C */ DMCHAR00_ANIM_44
} DmChar00Animation;

void func_80AA695C(DmChar00* self, PlayState* play); // 0x382270

#ifdef __cplusplus
}
#endif

#endif
