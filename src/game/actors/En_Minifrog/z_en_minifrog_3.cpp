/* armcc 5.04 b82 matched TU. */
/* FUN_0046e484 (0x46E484): an action that turns back, jumps, and moves to EnMinifrog_ContinueChoirCutscene when the
 * timer runs out. Written from the game's code. */
#include "game/actors/En_Minifrog/z_en_minifrog.h"

extern "C" {

void FUN_0046e484(EnMinifrog* self, PlayState* play) {
    EnMinifrog_TurnToMissingFrog(self);
    EnMinifrog_Jump(self);
    if (self->timer > 0) {
        self->timer--;
    } else {
        self->actionFunc = EnMinifrog_ContinueChoirCutscene;
    }
}
}
