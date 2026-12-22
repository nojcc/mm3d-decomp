#ifndef UNK_7B2700_H
#define UNK_7B2700_H

#include "types.h"

// The screens' state: the width and mode in use, and the two callbacks with the number of times each was due.
typedef struct Unk7B2700 {
    /* 0x000 */ char unk_000[0x8];
    /* 0x008 */ s32 width;
    /* 0x00C */ char unk_00C[0x148];
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ void (*unk_15C)(u32 name);
    /* 0x160 */ void (*unk_160)(u32 name);
    /* 0x164 */ u32 mode;
} Unk7B2700;

extern "C" {
extern Unk7B2700 D_007B2700;
}

#endif
