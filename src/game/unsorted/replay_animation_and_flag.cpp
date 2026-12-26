/* armcc 5.04 b82 matched TU. */
/* FUN_003c1a0c (0x3C1A0C): plays the actor's animation again once it ends, and flags that. Written from the game's
 * code. */
#include "global.h"

struct Unk3C1A0C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11E8];
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0x14];
    /* 0x13F8 */ u16 unk_13F8;
}; // size = 0x13FC

extern "C" {

void FUN_003c1a0c(Unk3C1A0C* self) {
    if (!SkelAnime_Update(self->skelAnime)) {
        self->unk_13F8 &= ~1;
    } else {
        FUN_0046bf8c(self->skelAnime, self->skelAnime->unk_3C.animation, 1.0f, 0.0f,
                     FUN_00240c08(self->skelAnime, self->skelAnime->unk_3C.animation), 2, 0.0f);
        self->unk_13F8 |= 1;
    }
}
}
