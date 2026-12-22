/* armcc 5.04 b82 matched TU. */
/* FUN_004e65a8 (0x4E65A8): copies the four bytes at +4 of its third argument to +0x86C6, +0x86C7, +0x86C8 and +0x8916
 * of its second, and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk4E65A8 {
    /* 0x0000 */ char unk_0000[0x86C6];
    /* 0x86C6 */ u8 unk_86C6;
    /* 0x86C7 */ u8 unk_86C7;
    /* 0x86C8 */ u8 unk_86C8;
    /* 0x86C9 */ char unk_86C9[0x24D];
    /* 0x8916 */ u8 unk_8916;
} Unk4E65A8;

typedef struct Unk4E65A8Arg {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ u8 unk_5;
    /* 0x6 */ u8 unk_6;
    /* 0x7 */ u8 unk_7;
} Unk4E65A8Arg;

extern "C" {

s32 FUN_004e65a8(u32 base, Unk4E65A8* arg1, Unk4E65A8Arg* arg2) {
    arg1->unk_86C6 = arg2->unk_4;
    arg1->unk_86C7 = arg2->unk_5;
    arg1->unk_86C8 = arg2->unk_6;
    arg1->unk_8916 = arg2->unk_7;
    return true;
}
}
