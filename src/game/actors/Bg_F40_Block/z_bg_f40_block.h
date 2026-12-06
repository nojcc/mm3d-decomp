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
    /* 0x20C */ char unk_20C[0x14];
    /* 0x220 */ BgF40BlockActionFunc actionFunc;
} BgF40Block;

void func_80BC4344(BgF40Block* self, PlayState* play); // 0x416EEC
void func_80BC44F4(BgF40Block* self, PlayState* play); // 0x446394

#ifdef __cplusplus
}
#endif

#endif
