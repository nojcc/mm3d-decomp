// Koume, injured in the Woods of Mystery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tru/z_en_tru.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRU_H
#define MM3D_Z_EN_TRU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTru;

typedef void (*EnTruActionFunc)(struct EnTru*, PlayState*);

typedef struct EnTru {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0xC84];
    /* 0xF04 */ EnTruActionFunc actionFunc;
    /* 0xF08 */ char unk_F08[0x6C];
    /* 0xF74 */ s32 msgScriptPos;
    /* 0xF78 */ char unk_F78[0x1E];
    /* 0xF96 */ u16 unk_34E;
    /* 0xF98 */ char unk_F98[0x4];
    /* 0xF9C */ MsgScript* msgScript;
    /* 0xFA0 */ char unk_FA0[0xA];
    /* 0xFAA */ s16 unk_362;
    /* 0xFAC */ char unk_FAC[0x14];
    /* 0xFC0 */ MsgScriptCallback msgScriptCallback;
    /* 0xFC4 */ s32 animIndex;
} EnTru;

typedef enum {
    /* 0 */ KOUME_ANIM_INJURED_LYING_DOWN,
    /* 1 */ KOUME_ANIM_INJURED_LYING_DOWN_MORPH,
    /* 2 */ KOUME_ANIM_TRY_GET_UP,
    /* 3 */ KOUME_ANIM_INJURED_RAISE_HEAD,
    /* 4 */ KOUME_ANIM_INJURED_TALK,
    /* 5 */ KOUME_ANIM_INJURED_HEAD_UP,
    /* 6 */ KOUME_ANIM_INJURED_HEAD_UP_MORPH,
    /* 7 */ KOUME_ANIM_TAKE,
    /* 8 */ KOUME_ANIM_SHAKE,
    /* 9 */ KOUME_ANIM_DRINK,
    /* 10 */ KOUME_ANIM_FINISHED_DRINKING,
    /* 11 */ KOUME_ANIM_HEALED,
    /* 12 */ KOUME_ANIM_HOVER1,
    /* 13 */ KOUME_ANIM_TAKE_OFF,
    /* 14 */ KOUME_ANIM_FLY,
    /* 15 */ KOUME_ANIM_HOVER2
} KoumeAnimation;

s32 EnTru_ChangeAnim(EnTru* self, s32 animIndex); // 0x2BB998
s32 func_80A86460(EnTru* self);                   // 0x347CFC
void func_80A881E0(EnTru* self, PlayState* play); // 0x52FFAC
void func_80A87FD0(EnTru* self, PlayState* play); // 0x5300F0

#ifdef __cplusplus
}
#endif

#endif
