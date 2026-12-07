// Koume, injured in the Woods of Mystery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tru/z_en_tru.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRU_H
#define MM3D_Z_EN_TRU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTru {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0xD16];
    /* 0xF96 */ u16 unk_34E;
    /* 0xF98 */ char unk_F98[0x12];
    /* 0xFAA */ s16 unk_362;
    /* 0xFAC */ char unk_FAC[0x18];
    /* 0xFC4 */ s32 animIndex;
} EnTru;

typedef enum {
    /* 0 */ KOUME_ANIM_INJURED_LYING_DOWN,
    /* 1 */ KOUME_ANIM_INJURED_LYING_DOWN_MORPH,
    /* 2 */ KOUME_ANIM_TRY_GET_UP
} KoumeAnimation;

s32 EnTru_ChangeAnim(EnTru* self, s32 animIndex); // 0x2BB998
s32 func_80A86460(EnTru* self);                   // 0x347CFC
void func_80A87FD0(EnTru* self, PlayState* play); // 0x5300F0

#ifdef __cplusplus
}
#endif

#endif
