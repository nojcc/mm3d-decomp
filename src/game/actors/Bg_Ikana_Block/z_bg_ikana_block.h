// Ikana Castle’s pushable block. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKANA_BLOCK_H
#define MM3D_Z_BG_IKANA_BLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaBlock;

typedef void (*BgIkanaBlockActionFunc)(struct BgIkanaBlock*, PlayState*);

typedef struct BgIkanaBlock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ BgIkanaBlockActionFunc actionFunc;
    /* 0x214 */ char unk_214[0x10];
    /* 0x224 */ Vec3s unk_224; // mm's unk_174
    /* 0x22A */ char unk_22A[0x1];
    /* 0x22B */ s8 unk_22B; // mm's unk_17B
    /* 0x22C */ u8 unk_22C; // mm's unk_17C
    /* 0x22D */ char unk_22D[0x1];
    /* 0x22E */ u8 unk_22E; // mm's unk_17E
    /* 0x22F */ s8 unk_22F; // mm's unk_17F
} BgIkanaBlock;

void func_80B7F0D0(BgIkanaBlock* self, PlayState* play); // 0x582B50
void func_80B7ED54(BgIkanaBlock* self);                  // 0x4C2FF8
void BgIkanaBlock_Update(Actor* thisx, PlayState* play); // 0x4C7DB8

#ifdef __cplusplus
}
#endif

#endif
