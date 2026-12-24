// A spider web that burns away. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Spdweb/z_bg_spdweb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_SPDWEB_H
#define MM3D_Z_BG_SPDWEB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BGSPDWEB_FF_0 0

struct BgSpdweb;

typedef void (*BgSpdwebActionFunc)(struct BgSpdweb*, PlayState*);

typedef struct BgSpdweb {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgSpdwebActionFunc actionFunc;
    /* 0x210 */ u8 switchFlag;
    /* 0x211 */ u8 unk_161;  // mm's unk_161
    /* 0x212 */ s16 unk_162; // mm's unk_162
    /* 0x214 */ f32 unk_164; // mm's unk_164
    /* 0x218 */ ColliderTris collider;
    /* 0x238 */ ColliderTrisElement colliderElements[4];
    /* 0x3A8 */ char unk_3A8[0x4];
    /* 0x3AC */ void* model; // MM3D's
    /* 0x3B0 */ char unk_3B0[0x4];
} BgSpdweb; // size = 0x3B4

void func_809CE234(BgSpdweb* self, PlayState* play); // 0x337328
void func_809CE830(BgSpdweb* self, PlayState* play); // 0x30CE30
void FUN_003c473c(Actor* thisx, PlayState* play);    // 0x3C473C, mm's BgSpdweb_Destroy

#ifdef __cplusplus
}
#endif

#endif
