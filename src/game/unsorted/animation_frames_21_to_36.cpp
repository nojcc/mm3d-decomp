/* armcc 5.04 b82 matched TU. */
/* FUN_00411fbc (0x411FBC): plays frames 21 to 36 of the actor's animation again once it ends, and flags that. Written
 * from the game's code. */
#include "global.h"

struct Unk345FEC {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11E8];
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0x14];
    /* 0x13F8 */ u16 flags;
}; // size = 0x13FC

extern "C" {

void FUN_00411fbc(Unk345FEC* self, PlayState* play) {
    if (!SkelAnime_Update(self->skelAnime)) {
        self->flags &= ~1;
    } else {
        FUN_0046bf8c(self->skelAnime, self->skelAnime->animation, 1.0f, 21.0f, 36.0f, 2, 0.0f);
        self->flags |= 1;
    }
}
}
