/* armcc 5.04 b82 matched TU. */
/* FUN_00503108 (0x503108): stores the byte at +1 of its third argument at +0xC4D0 of its second and its first argument
 * plus the word at +4 of its third at +0xC4D4, and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk503108 {
    /* 0x0000 */ char unk_0000[0xC4D0];
    /* 0xC4D0 */ u8 unk_C4D0;
    /* 0xC4D1 */ char unk_C4D1[0x3];
    /* 0xC4D4 */ u32 unk_C4D4;
} Unk503108;

typedef struct Unk503108Arg {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u32 unk_4;
} Unk503108Arg;

extern "C" {

s32 FUN_00503108(u32 base, Unk503108* arg1, Unk503108Arg* arg2) {
    arg1->unk_C4D0 = arg2->unk_1;
    arg1->unk_C4D4 = base + arg2->unk_4;
    return true;
}
}
