// The object D_006A44E4 points to, as far as FUN_00136624 and FUN_00129154 use it. Nothing names the type.
#ifndef MM3D_UNK_136624_H
#define MM3D_UNK_136624_H

#include "types.h"

typedef struct Unk136624 {
    /* 0x000 */ u32 flags;   // bit 0 is set when a buffer to draw to changes (0x12923C)
    /* 0x004 */ u32 unk_004; // the bits FUN_00129b78 has taken
    /* 0x008 */ u32 unk_008; // bits FUN_00129b78 leaves out
    /* 0x00C */ char unk_00C[0x100];
    /* 0x10C */ u32 unk_10C[33]; // cleared for bit 6
    /* 0x190 */ u32 unk_190[33]; // cleared for bit 6
    /* 0x214 */ char unk_214[0x55C];
    /* 0x770 */ u32 unk_770;
} Unk136624;

#endif
