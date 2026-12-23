/* armcc 5.04 b82 matched TU. */
/* FUN_003b884c (0x3B884C): adds a thirtieth to the float at +0xC, up to 1, where it sets the byte at +0x13. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk3B884C {
    /* 0x00 */ char unk_0[0xC];
    /* 0x0C */ f32 unk_C;
    /* 0x10 */ char unk_10[0x3];
    /* 0x13 */ u8 unk_13;
} Unk3B884C;

extern "C" {

void FUN_003b884c(Unk3B884C* self) {
    self->unk_C += 1.0f / 30.0f;
    if (self->unk_C >= 1.0f) {
        self->unk_C = 1.0f;
        self->unk_13 = 1;
    }
}
}
