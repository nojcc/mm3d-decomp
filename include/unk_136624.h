// The object D_006A44E4 points to, as far as FUN_00136624 and FUN_00129154 use it. Nothing names the type.
#ifndef MM3D_UNK_136624_H
#define MM3D_UNK_136624_H

#include "types.h"

typedef struct Unk136624 {
    /* 0x000 */ u32 flags; // bit 0 is set when a buffer to draw to changes (0x12923C)
    /* 0x004 */ char unk_004[0x76C];
    /* 0x770 */ u32 unk_770;
} Unk136624;

#endif
