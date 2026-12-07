// The Peahat and its larvae. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Peehat/z_en_peehat.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PEEHAT_H
#define MM3D_Z_EN_PEEHAT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPeehat;

typedef void (*EnPeehatActionFunc)(struct EnPeehat*, PlayState*);

typedef struct EnPeehat {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x418];
    /* 0x698 */ EnPeehatActionFunc actionFunc;
    /* 0x69C */ u8 unk_2AC;
    /* 0x69D */ char unk_69D[0x3];
    /* 0x6A0 */ s16 unk_2B0;
    /* 0x6A2 */ s16 unk_2B2;
    /* 0x6A4 */ s16 unk_2B4;
    /* 0x6A6 */ char unk_6A6[0xE];
    /* 0x6B4 */ f32 unk_2C4;
    /* 0x6B8 */ char unk_6B8[0xFC];
    /* 0x7B4 */ ColliderCylinder colliderCylinder;
    /* 0x80C */ char unk_80C[0x68];
    /* 0x874 */ ColliderTris colliderTris;
} EnPeehat;

#define NA_SE_EN_PIHAT_SM_FLY 0x10005EC  // SFX_FLAG folded in
#define NA_SE_EN_EXTINCT 0x10004E0       // SFX_FLAG folded in
#define NA_SE_EN_PIHAT_SM_DEAD 0x10005ED // SFX_FLAG folded in
#define NA_SE_EN_PIHAT_UP 0x10005BC      // SFX_FLAG folded in
#define NA_SE_EN_PIHAT_DAMAGE 0x10005BE  // SFX_FLAG folded in

#define OBJECT_PH_ANIM_000844 ((struct AnimationHeader*)3) // mm's object_ph_Anim_000844, an index
#define OBJECT_PH_ANIM_0009C4 ((struct AnimationHeader*)0) // mm's object_ph_Anim_0009C4, an index

// mm's per-frame step at 30 frames a second: x * 2 / 3, rounded half away from zero
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

void func_80897A94(EnPeehat* self, PlayState* play); // 0x2C658C
void func_80898338(EnPeehat* self, PlayState* play); // 0x252CB4
void func_808976DC(EnPeehat* self, PlayState* play); // 0x5735CC
void func_80898454(EnPeehat* self, PlayState* play); // 0x565688

#ifdef __cplusplus
}
#endif

#endif
