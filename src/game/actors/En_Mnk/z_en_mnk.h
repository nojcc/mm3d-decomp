// A monkey. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mnk/z_en_mnk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MNK_H
#define MM3D_Z_EN_MNK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMnk;

typedef void (*EnMnkActionFunc)(struct EnMnk*, PlayState*);

typedef struct EnMnk {
    /* 0x000 */ Actor actor; // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x6E8];
    /* 0x974 */ SkelAnime propSkelAnime;
    /* 0xA00 */ char unk_A00[0x23A];
    /* 0xC3A */ s16 animIndex;
    /* 0xC3C */ char unk_C3C[0x10];
    /* 0xC4C */ s16 cueId; // mm's name
    /* 0xC4E */ char unk_C4E[0xE];
    /* 0xC5C */ s32 unk_3E0; // mm's name
    /* 0xC60 */ char unk_C60[0x4];
    /* 0xC64 */ EnMnkActionFunc actionFunc;
} EnMnk;

extern u8 sMonkeyAnimations[]; // 0x67D75A: the animations by index, an index each

void EnMnk_Monkey_ChangeAnim(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames); // 0x3EDA48
void EnMnk_Monkey_TalkAfterSaved(EnMnk* self, PlayState* play);                         // 0x445A6C
void func_80AB92CC(EnMnk* self, PlayState* play);                                       // 0x5767E4
void FUN_003ebea0(EnMnk* self, PlayState* play);                                        // 0x3EBEA0

#ifdef __cplusplus
}
#endif

#endif
