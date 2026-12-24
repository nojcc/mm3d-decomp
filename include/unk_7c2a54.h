#ifndef UNK_7C2A54_H
#define UNK_7C2A54_H

#include "types.h"

// A counter and whether it is on.
typedef struct Unk7C2A54 {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ u8 active;
    /* 0x19 */ u8 count;
} Unk7C2A54;

// The same file's data from 0x7C2754: FUN_0019346c reaches the word at +0x32C from there.
typedef struct Unk7C2754 {
    /* 0x000 */ char unk_000[0x300];
    /* 0x300 */ Unk7C2A54 unk_300; // D_007C2A54
    /* 0x31A */ char unk_31A[0x12];
    /* 0x32C */ u32 unk_32C;
} Unk7C2754;

extern "C" {
extern Unk7C2A54 D_007C2A54;
extern Unk7C2754 D_007C2754;
}

#endif
