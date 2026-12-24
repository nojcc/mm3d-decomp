// Stone Tower Temple's floor switch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_F40_Switch/z_bg_f40_switch.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_F40_SWITCH_H
#define MM3D_Z_BG_F40_SWITCH_H

#include "global.h"

struct BgF40Switch;

typedef void (*BgF40SwitchActionFunc)(struct BgF40Switch*, PlayState*);

typedef struct BgF40Switch {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model1; // MM3D's two models
    /* 0x210 */ void* model2;
    /* 0x214 */ char unk_214[0x2];
    /* 0x216 */ s8 isPressed;
    /* 0x217 */ char unk_217[0x5];
    /* 0x21C */ BgF40SwitchActionFunc actionFunc;
} BgF40Switch; // size = 0x220

#endif
