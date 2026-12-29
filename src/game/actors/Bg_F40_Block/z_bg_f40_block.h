// A moving block in Stone Tower Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_F40_Block/z_bg_f40_block.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_F40_BLOCK_H
#define MM3D_Z_BG_F40_BLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BGF40BLOCK_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0xFE00) >> 9)

struct BgF40Block;

typedef void (*BgF40BlockActionFunc)(struct BgF40Block*, PlayState*);

typedef struct BgF40Block {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ s32 unk_160;
    /* 0x214 */ s32 unk_164;
    /* 0x218 */ s32 unk_168;
    /* 0x21C */ void* model; // MM3D's
    /* 0x220 */ BgF40BlockActionFunc actionFunc;
    /* 0x224 */ s16 csId; // FUN_0046c0dc stops it when timer runs out
    /* 0x226 */ u16 timer;
} BgF40Block;

void func_80BC4344(BgF40Block* self, PlayState* play);          // 0x416EEC
void func_80BC44F4(BgF40Block* self, PlayState* play);          // 0x446394
s32 func_80BC3D08(BgF40Block* self, PlayState* play, s32 arg2); // 0x24AFD8
void func_80BC41AC(BgF40Block* self, PlayState* play);          // 0x2AC378
void func_80BC4228(BgF40Block* self, PlayState* play);          // 0x2AC3E0
void func_80BC43CC(BgF40Block* self, PlayState* play);          // 0x2D0A5C
void func_80BC4448(BgF40Block* self, PlayState* play);          // 0x2D0AC4
void func_80BC4530(BgF40Block* self, PlayState* play);          // 0x2AC50C

#ifdef __cplusplus
}
#endif

#endif
