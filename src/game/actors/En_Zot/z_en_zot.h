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
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xAE0];
    /* 0xD64 */ Actor* unk_2D8[5]; // mm's unk_2D8
    /* 0xD78 */ char unk_D78[0x8];
    /* 0xD80 */ s16 unk_D80; // mm's unk_2D4, an s32 there
    /* 0xD82 */ char unk_D82[0x2];
    /* 0xD84 */ u16 unk_D84; // mm's unk_2F2
    /* 0xD86 */ char unk_D86[0x2];
    /* 0xD88 */ EnZotActionFunc actionFunc;
} EnZot;

void func_80B97D6C(EnZot* self, PlayState* play); // 0x385114
void func_80B97194(EnZot* self, PlayState* play); // 0x282694
void func_80B97240(EnZot* self, PlayState* play); // 0x28273C
void func_80B97708(EnZot* self, PlayState* play); // 0x312770
void func_80B98348(EnZot* self, PlayState* play); // 0x48ECDC
void func_80B98728(EnZot* self, PlayState* play); // 0x3EAC9C
void func_80B9854C(EnZot* self, PlayState* play); // 0x3EAC10
void func_80B985EC(EnZot* self, PlayState* play); // 0x4458D4
void func_80B98998(EnZot* self, PlayState* play); // 0x2CF974
void func_80B9849C(EnZot* self, PlayState* play); // 0x3831AC
void func_80B98AD0(EnZot* self, PlayState* play); // 0x3430C4
void func_80B98CA8(EnZot* self, PlayState* play); // 0x25B214
void func_80B992C0(EnZot* self, PlayState* play); // 0x287700
void func_80B97E4C(EnZot* self, PlayState* play); // 0x3851C4
void func_80B97CC8(EnZot* self, PlayState* play); // 0x3446E8

void func_80B96D4C(EnZot* self);                                // 0x3B77D0
void func_80B973BC(EnZot* self, PlayState* play);               // 0x4474F8
void func_80B990A4(EnZot* self, PlayState* play);               // 0x288064
void func_80B97B5C(EnZot* self, PlayState* play);               // 0x284A5C
s32 func_80B96E5C(EnZot* self);                                 // 0x2A2714
void EnZot_ChangeAnim(EnZot* self, s16 animIndex, u8 animMode); // 0x3EDDEC

typedef enum EnZotAnimation {
    /* 0 */ ENZOT_ANIM_0,
    /* 1 */ ENZOT_ANIM_1,
    /* 2 */ ENZOT_ANIM_2,
    /* 3 */ ENZOT_ANIM_3,
    /* 4 */ ENZOT_ANIM_4,
    /* 5 */ ENZOT_ANIM_5,
    /* 6 */ ENZOT_ANIM_6
} EnZotAnimation;

#ifdef __cplusplus
}
#endif

#endif
