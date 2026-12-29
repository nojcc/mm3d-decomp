// The object FUN_005f325c and FUN_005f3288 play animations on.
#ifndef MM3D_UNK_5F325C_H
#define MM3D_UNK_5F325C_H

#include "global.h"

// A player and the animations it plays.
typedef struct Unk5F5204Anims {
    /* 0x0 */ UiAnimPlayer* player;
    /* 0x4 */ UiAnim* anims[1]; // as many as the layout has
} Unk5F5204Anims;

typedef struct Unk5F325C {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ Unk5F5204Anims unk_170;
} Unk5F325C;

#endif
