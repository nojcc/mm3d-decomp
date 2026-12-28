/* armcc 5.04 b82 matched TU. */
/* FUN_00143764 (0x143764): whether the word at +0x1B4 is the one at +0xC of what +0x198 points to, and the byte at
 * +8 there is set. Written from the game's code. */
#include "global.h"

struct Unk143764Unk198 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
    /* 0xC */ u32 unk_C;
};

struct Unk143764 {
    /* 0x000 */ char unk_000[0x198];
    /* 0x198 */ Unk143764Unk198* unk_198;
    /* 0x19C */ char unk_19C[0x18];
    /* 0x1B4 */ u32 unk_1B4;
};

extern "C" {

s32 FUN_00143764(Unk143764* self) {
    return self->unk_198->unk_C == self->unk_1B4 && self->unk_198->unk_8;
}
}
