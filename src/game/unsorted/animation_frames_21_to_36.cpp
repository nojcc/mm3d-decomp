/* armcc 5.04 b82 matched TU. */
/* FUN_00411fbc (0x411FBC): plays frames 21 to 36 of the actor's animation again once it ends, and flags that. Written
 * from the game's code. */
#include "global.h"
#include "unk_345fec.h"

extern "C" {

void FUN_00411fbc(Unk345FEC* self, PlayState* play) {
    if (!SkelAnime_Update(self->skelAnime)) {
        self->flags &= ~1;
    } else {
        FUN_0046bf8c(self->skelAnime, self->skelAnime->unk_3C.animation, 1.0f, 21.0f, 36.0f, 2, 0.0f);
        self->flags |= 1;
    }
}
}
