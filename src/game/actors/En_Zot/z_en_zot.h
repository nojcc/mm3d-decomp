// A Zora in the Zora Hall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zot/z_en_zot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOT_H
#define MM3D_Z_EN_ZOT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZot;

typedef void (*EnZotActionFunc)(struct EnZot*, PlayState*);

typedef struct EnZot {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB90];
    /* 0xD88 */ EnZotActionFunc actionFunc;
} EnZot;

void func_80B96D4C(EnZot* self);                                // 0x3B77D0
void func_80B973BC(EnZot* self, PlayState* play);               // 0x4474F8
void func_80B990A4(EnZot* self, PlayState* play);               // 0x288064
void func_80B97B5C(EnZot* self, PlayState* play);               // 0x284A5C
s32 func_80B96E5C(EnZot* self);                                 // 0x2A2714
void EnZot_ChangeAnim(EnZot* self, s16 animIndex, u8 animMode); // 0x3EDDEC

typedef enum EnZotAnimation {
    /* 0 */ ENZOT_ANIM_0
} EnZotAnimation;

#ifdef __cplusplus
}
#endif

#endif
