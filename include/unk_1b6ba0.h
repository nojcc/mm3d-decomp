// A button with an animation player and its four animations, as far as FUN_001b6ba0, FUN_001b6be4 and FUN_001b6c2c
// read it.
#ifndef MM3D_UNK_1B6BA0_H
#define MM3D_UNK_1B6BA0_H

#include "global.h"
#include "z3Dlayout.h"

typedef struct Unk1B6BA0 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ UiAnimPlayer* player;
    /* 0x174 */ UiAnim* anims[4];
} Unk1B6BA0;

#endif
