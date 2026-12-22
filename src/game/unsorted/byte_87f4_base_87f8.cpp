/* armcc 5.04 b82 matched TU. */
/* FUN_004dd700 (0x4DD700): stores the byte at +1 of its third argument at +0x87F4 of its second and its first argument
 * plus the word at +4 of its third at +0x87F8, and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk4DD700 {
    /* 0x0000 */ char unk_0000[0x87F4];
    /* 0x87F4 */ u8 unk_87F4;
    /* 0x87F5 */ char unk_87F5[0x3];
    /* 0x87F8 */ u32 unk_87F8;
} Unk4DD700;

typedef struct Unk4DD700Arg {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u32 unk_4;
} Unk4DD700Arg;

extern "C" {

s32 FUN_004dd700(u32 base, Unk4DD700* arg1, Unk4DD700Arg* arg2) {
    arg1->unk_87F4 = arg2->unk_1;
    arg1->unk_87F8 = base + arg2->unk_4;
    return true;
}
}
