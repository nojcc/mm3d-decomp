/* armcc 5.04 b82 matched TU. */
/* FUN_00123770, FUN_00123838 and FUN_005d0398 (0x123770, 0x123838, 0x5D0398): each stores its two arguments in a
 * word of D_006A3E14 and the word 0x40 after it (+0x2C, +0x20 and +0x14). Written from the game's code. */
#include "global.h"

typedef struct Unk6A3E14 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ char unk_24[0x8];
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ char unk_30[0x24];
    /* 0x54 */ u32 unk_54;
    /* 0x58 */ char unk_58[0x8];
    /* 0x60 */ u32 unk_60;
    /* 0x64 */ char unk_64[0x8];
    /* 0x6C */ u32 unk_6C;
} Unk6A3E14;

extern "C" {

extern Unk6A3E14 D_006A3E14;

void FUN_00123770(u32 arg0, u32 arg1) {
    D_006A3E14.unk_2C = arg0;
    D_006A3E14.unk_6C = arg1;
}

void FUN_00123838(u32 arg0, u32 arg1) {
    D_006A3E14.unk_20 = arg0;
    D_006A3E14.unk_60 = arg1;
}

void FUN_005d0398(u32 arg0, u32 arg1) {
    D_006A3E14.unk_14 = arg0;
    D_006A3E14.unk_54 = arg1;
}
}
