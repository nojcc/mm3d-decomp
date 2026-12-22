/* armcc 5.04 b82 matched TU. */
/* FUN_0043e680 (0x43E680): unpacks the byte: with bit 0x80 its four fields, otherwise only whether it is 1. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk43E680 {
    /* 0x0 */ char unk_0[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
} Unk43E680;

extern "C" {

void FUN_0043e680(Unk43E680* self, u32 value) {
    if (value & 0x80) {
        self->unk_10 = (value >> 5) & 1;
        self->unk_11 = (value >> 3) & 3;
        self->unk_12 = value & 1;
        self->unk_13 = (value >> 1) & 3;
    } else {
        self->unk_10 = value == 1;
    }
}
}
