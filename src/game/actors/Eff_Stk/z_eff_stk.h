// Skull Kid's effects (calling down the moon, cursing Link). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Eff_Stk/z_eff_stk.h, with MM3D's offsets.
#ifndef MM3D_Z_EFF_STK_H
#define MM3D_Z_EFF_STK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EffStk;

typedef void (*EffStkActionFunc)(struct EffStk*, PlayState*);

typedef struct EffStk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8]; // mm's unk144, unk146 and unk148, by their places
    /* 0x200 */ EffStkActionFunc actionFunc;
    /* 0x204 */ struct Model* model; // MM3D's
} EffStk;                            // size = 0x208

void FUN_003c8350(Actor* thisx, PlayState* play); // 0x3C8350, mm's EffStk_Update

#ifdef __cplusplus
}
#endif

#endif
