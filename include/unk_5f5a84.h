// An object with a layout animation player at +0x1CC, as FUN_005f5a84 and FUN_005f6238 use it. Its class is not known.
#ifndef MM3D_UNK_5F5A84_H
#define MM3D_UNK_5F5A84_H

#include "global.h"

typedef struct Unk5F5A84 {
    /* 0x000 */ char unk_000[0x1CC];
    /* 0x1CC */ UiAnimPlayer* player;
    /* 0x1D0 */ char unk_1D0[0x58];
    /* 0x228 */ UiAnim* anim;
} Unk5F5A84;

extern "C" {
void FUN_005f5a84(Unk5F5A84* self, s32 atEnd); // 0x5F5A84: plays anim, from its start or its end
void FUN_005f6238(Unk5F5A84* self);            // 0x5F6238: stops player
}

#endif
