// Great Bay Temple's waterwheels and switches. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dblue_Movebg/z_bg_dblue_movebg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DBLUE_MOVEBG_H
#define MM3D_Z_BG_DBLUE_MOVEBG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgDblueMovebg;

typedef void (*BgDblueMovebgActionFunc)(struct BgDblueMovebg*, PlayState*);

// MM3D's offsets; mm's fields after actionFunc sit 0xB4 further on.
typedef struct BgDblueMovebg {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgDblueMovebgActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x24];
    /* 0x234 */ s16 unk_180; // mm's name, after its offset there
    /* 0x236 */ char unk_236[0x34];
    /* 0x26A */ s16 csIdList[2];
    /* 0x26E */ char unk_26E[0x16];
    /* 0x284 */ s16 unk_1D0; // mm's name, after its offset there
} BgDblueMovebg;

void func_80A2A714(BgDblueMovebg* self, PlayState* play); // 0x30559C
void func_80A2AAB8(BgDblueMovebg* self, PlayState* play); // 0x3054C4

#ifdef __cplusplus
}
#endif

#endif
