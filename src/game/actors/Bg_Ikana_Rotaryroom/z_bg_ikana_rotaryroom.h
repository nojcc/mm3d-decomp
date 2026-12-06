// The rotating room in Ikana Castle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_BG_IKANA_ROTARYROOM_H
#define MM3D_Z_BG_IKANA_ROTARYROOM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaRotaryroom;

typedef void (*BgIkanaRotaryroomActionFunc)(struct BgIkanaRotaryroom*, PlayState*);

typedef struct BgIkanaRotaryroom {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x208 */ char unk_208[0xC8];
    /* 0x2D0 */ BgIkanaRotaryroomActionFunc unk_200; // mm's unk_200
    /* 0x2D4 */ char unk_2D4[0x2C0];
    /* 0x594 */ s16 unk_584; // mm's unk_584
} BgIkanaRotaryroom;

void func_80B81A80(BgIkanaRotaryroom* self, PlayState* play); // 0x586C00

#ifdef __cplusplus
}
#endif

#endif
