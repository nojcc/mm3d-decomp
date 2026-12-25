// Wolfos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Wf/z_en_wf.h, as far as the
// functions in this directory read it.
#ifndef MM3D_Z_EN_WF_H
#define MM3D_Z_EN_WF_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWf;

typedef void (*EnWfActionFunc)(struct EnWf*, PlayState*);

// MM3D's offsets.
typedef struct EnWf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA78];
    /* 0xCFC */ EnWfActionFunc actionFunc;
    /* 0xD00 */ char unk_D00[0x6];
    /* 0xD06 */ s16 unk_29A; // mm's name, after its offset there
    /* 0xD08 */ char unk_D08[0x2];
    /* 0xD0A */ s16 unk_29E; // mm's name, after its offset there
    /* 0xD0C */ s16 unk_2A0; // mm's name, after its offset there
    /* 0xD0E */ u16 unk_2A2; // mm's name, after its offset there
    /* 0xD10 */ char unk_D10[0x8C];
    /* 0xD9C */ ColliderJntSph collider1;
    /* 0xDBC */ char unk_DBC[0x140];
    /* 0xEFC */ ColliderCylinder collider2;
} EnWf;

#define NA_SE_EN_WOLFOS_CRY 0x10004A6 // SFX_FLAG folded in
#define NA_SE_EN_TEKU_JUMP 0x10004D4

#define EN_WF_ANIM_RUN ((struct AnimationHeader*)1)      // mm's gWolfosRunAnim
#define EN_WF_ANIM_SIDESTEP ((struct AnimationHeader*)2) // mm's gWolfosSidestepAnim
#define EN_WF_ANIM_BACKFLIP ((struct AnimationHeader*)3) // mm's gWolfosBackflipAnim
#define EN_WF_ANIM_BLOCK ((struct AnimationHeader*)4)    // mm's gWolfosBlockAnim

s32 func_8099408C(PlayState* play, EnWf* self);            // 0x52F9FC
s32 func_80990948(PlayState* play, EnWf* self, s16 arg2);  // 0x519FDC
void func_80990C6C(EnWf* self, PlayState* play, s32 arg2); // 0x2A249C
void FUN_002f7d0c(EnWf* self, PlayState* play);            // 0x2F7D0C: mm's func_809922B4
void FUN_002a4a60(EnWf* self, PlayState* play);            // 0x2A4A60: mm's func_809928CC
void func_80991948(EnWf* self);                            // 0x3038A4
void func_80991438(EnWf* self);                            // 0x3BC160
void func_8099149C(EnWf* self, PlayState* play);           // 0x2A6310
void func_8099177C(EnWf* self, PlayState* play);           // 0x33B868
void func_80992A74(EnWf* self, PlayState* play);           // 0x414CC8
void func_80992B8C(EnWf* self, PlayState* play);           // 0x305CB4
void FUN_003796bc(EnWf* self, PlayState* play);            // 0x3796BC
void FUN_0056b854(EnWf* self, PlayState* play);            // 0x56B854

#ifdef __cplusplus
}
#endif

#endif
