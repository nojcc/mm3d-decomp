/* armcc 5.04 b82 matched TU. */
/* FUN_001c02e4 (0x1C02E4): sets the float at +0xD8 from 0 up, the one at +0xCC unless it is 1, and the byte at +0xE5.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1C02E4 {
    /* 0x00 */ char unk_00[0xCC];
    /* 0xCC */ f32 unk_CC;
    /* 0xD0 */ char unk_D0[0x8];
    /* 0xD8 */ f32 unk_D8;
    /* 0xDC */ char unk_DC[0x9];
    /* 0xE5 */ u8 unk_E5;
} Unk1C02E4;

extern "C" {

void FUN_001c02e4(Unk1C02E4* self, f32 a, f32 b, u8 c) {
    if (a >= 0.0f) {
        self->unk_D8 = a;
    }
    if (b != 1.0f) {
        self->unk_CC = b;
    }
    self->unk_E5 = c;
}
}
