// Koume in the woods, after the woods were cursed. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tru_Mt/z_en_tru_mt.h, as far as EnTruMt_ChangeAnim reads it.
#ifndef MM3D_Z_EN_TRU_MT_H
#define MM3D_Z_EN_TRU_MT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnTruMtAnimation {
    /* 0x00 */ KOUME_MT_ANIM_INJURED_LYING_DOWN,
    /* 0x01 */ KOUME_MT_ANIM_INJURED_LYING_DOWN_MORPH,
    /* 0x02 */ KOUME_MT_ANIM_TRY_GET_UP,
    /* 0x03 */ KOUME_MT_ANIM_INJURED_RAISE_HEAD,
    /* 0x04 */ KOUME_MT_ANIM_INJURED_TALK,
    /* 0x05 */ KOUME_MT_ANIM_INJURED_HEAD_UP,
    /* 0x06 */ KOUME_MT_ANIM_INJURED_HEAD_UP_MORPH,
    /* 0x07 */ KOUME_MT_ANIM_TAKE,
    /* 0x08 */ KOUME_MT_ANIM_SHAKE,
    /* 0x09 */ KOUME_MT_ANIM_DRINK,
    /* 0x0A */ KOUME_MT_ANIM_FINISHED_DRINKING,
    /* 0x0B */ KOUME_MT_ANIM_HEALED,
    /* 0x0C */ KOUME_MT_ANIM_HOVER1,
    /* 0x0D */ KOUME_MT_ANIM_TAKE_OFF,
    /* 0x0E */ KOUME_MT_ANIM_FLY,
    /* 0x0F */ KOUME_MT_ANIM_HOVER2,
    // Index 0x10 is an entry mm does not have: animation index 0xF, once, morph -4.
    /* 0x11 */ KOUME_MT_ANIM_MAX = 0x11
} EnTruMtAnimation;

struct EnTruMt;

typedef void (*EnTruMtActionFunc)(struct EnTruMt*, PlayState*);

typedef struct EnTruMt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnTruMtActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0xDB8];
    /* 0xFB4 */ Path* path;  // 0x52A358
    /* 0xFB8 */ s32 unk_36C; // mm's name (0x52A364)
    /* 0xFBC */ char unk_FBC[0x18];
    /* 0xFD4 */ s16 unk_388;   // mm's name
    /* 0xFD6 */ s16 unk_38A;   // mm's name
    /* 0xFD8 */ s16 unk_38C;   // mm's name
    /* 0xFDA */ Vec3s unk_38E; // mm's name
} EnTruMt;

void func_80B76BB8(EnTruMt* self, PlayState* play); // 0x2D6C64
void func_80B76C38(EnTruMt* self, PlayState* play); // 0x2B2968

// mm's sAnimationInfo. Not from C yet.
extern AnimationInfoS sEnTruMtAnimationInfo[KOUME_MT_ANIM_MAX]; // 0x00686A18

// The last-frame locals are s32: FUN_00240c08's return is used whole, with no sxth at the call.
s32 EnTruMt_ChangeAnim(SkelAnime* skelAnime, s16 animIndex); // 0x5306F8

#ifdef __cplusplus
}
#endif

#endif
