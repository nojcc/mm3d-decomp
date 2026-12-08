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
    /* 0x288 */ char unk_288[0x9DC];
    /* 0xC64 */ EnMnkActionFunc actionFunc;
} EnMnk;

void EnMnk_Monkey_ChangeAnim(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames); // 0x3EDA48
void EnMnk_Monkey_TalkAfterSaved(EnMnk* self, PlayState* play);                         // 0x445A6C

#ifdef __cplusplus
}
#endif

#endif
