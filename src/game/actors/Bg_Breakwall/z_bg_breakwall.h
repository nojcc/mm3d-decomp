// Breakable walls and other scenery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Breakwall/z_bg_breakwall.h, with the fields the game's code for the actor shows.
#ifndef MM3D_Z_BG_BREAKWALL_H
#define MM3D_Z_BG_BREAKWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgBreakwall;

typedef void (*BgBreakwallActionFunc)(struct BgBreakwall*, PlayState*);

typedef struct BgBreakwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* unk_20C; // a model
    /* 0x210 */ void* unk_210; // a model
    /* 0x214 */ s8 objectSlot;
    /* 0x215 */ u8 switchFlag;
    /* 0x216 */ u8 alpha; // mm's unk_15E
    /* 0x217 */ char unk_217[0x1];
    /* 0x218 */ BgBreakwallActionFunc actionFunc;
} BgBreakwall; // size = 0x21C

void func_808B78DC(BgBreakwall* self, PlayState* play); // 0x3BF7A0

#ifdef __cplusplus
}
#endif

#endif
