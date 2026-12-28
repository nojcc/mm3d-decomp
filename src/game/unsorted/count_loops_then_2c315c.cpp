/* armcc 5.04 b82 matched TU. */
/* FUN_00570d80 (0x570D80): counts its animation's loops, and floats (FUN_002c315c) after the last or once the
 * player is within 600. Written from the game's code. */
#include "unk_2c315c.h"

extern "C" {
void FUN_00570d80(Unk2C315C* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f)) {
        if (self->unk_28E != 0) {
            self->unk_28E--;
        }
    }

    if ((self->unk_28E == 0) || (self->actor.xzDistToPlayer < 600.0f)) {
        FUN_002c315c(self);
    }
}
}
