#ifndef UNK_7B2700_H
#define UNK_7B2700_H

#include "types.h"

// The screens' state: the width and mode in use, and the two callbacks with the number of times each was due.
typedef struct Unk7B2700 {
    /* 0x000 */ char unk_000[0x8];
    /* 0x008 */ s32 width;
    /* 0x00C */ char unk_00C[0x5];
    /* 0x011 */ u8 unk_011; // FUN_00148a14 waits while it is set
    /* 0x012 */ char unk_012[0x142];
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ void (*unk_15C)(u32 name);
    /* 0x160 */ void (*unk_160)(u32 name);
    /* 0x164 */ u32 mode;
    /* 0x168 */ char unk_168[0x8];
    /* 0x170 */ void (*unk_170)(void); // called when the wait takes longer than unk_178
    /* 0x174 */ char unk_174[0x4];
    /* 0x178 */ s64 unk_178; // system ticks; 0 for no limit
} Unk7B2700;

extern "C" {
extern Unk7B2700 D_007B2700;
}

#endif
