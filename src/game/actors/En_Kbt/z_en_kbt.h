// Zubora, the Mountain Smithy's apprentice. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kbt/z_en_kbt.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KBT_H
#define MM3D_Z_EN_KBT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKbt;

typedef void (*EnKbtActionFunc)(struct EnKbt*, PlayState*);

// MM3D's offsets.
typedef struct EnKbt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284_pad[0x80C];
    /* 0xA90 */ u16 unk_27C; // mm's names, after their offsets there
    /* 0xA92 */ char unk_A92[0x1];
    /* 0xA93 */ u8 unk_27F;
    /* 0xA94 */ s16 animIndex;
    /* 0xA96 */ s16 unk_282;
    /* 0xA98 */ s16 unk_284;
    /* 0xA9A */ char unk_A9A[0x2];
    /* 0xA9C */ EnKbtActionFunc actionFunc;
} EnKbt;

#define ENKBT_ANIM_0 0
#define ENKBT_ANIM_1 1
#define ENKBT_ANIM_2 2
#define ENKBT_ANIM_3 3
#define ENKBT_ANIM_4 4
#define ENKBT_ANIM_5 5
#define ENKBT_ANIM_6 6
#define ENKBT_ANIM_7 7
#define ENKBT_ANIM_8 8
#define ENKBT_ANIM_9 9
#define ENKBT_ANIM_10 10
#define ENKBT_ANIM_11 11
#define ENKBT_ANIM_12 12
#define ENKBT_ANIM_13 13 // MM3D's

void FUN_0039d088(Actor* thisx, PlayState* play);  // 0x39D088, mm's EnKbt_Update
void func_80B3415C(EnKbt* self);                   // 0x3ED784
void EnKbt_ChangeAnim(EnKbt* self, s32 animIndex); // 0x3ED910

#ifdef __cplusplus
}
#endif

#endif
