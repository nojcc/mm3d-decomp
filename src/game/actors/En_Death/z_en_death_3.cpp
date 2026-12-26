/* armcc 5.04 b82 matched TU. */
/* FUN_00271f84 (0x271F84): as mm's EnDeath_EndSwingAttack: ends the swing and goes back to approaching the player.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

void FUN_00271f84(EnDeath* self, PlayState* play) {
    self->actionTimer++;
    if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        self->unk_9D58 &= ~1;
        self->unk_8CB0 = 0;
        Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x200);
    }
    if (FUN_004cfab0(&self->skelAnime)) {
        self->actor.shape.rot.x = 0;
        EnDeath_SetupApproachPlayer(self);
    }
}
}
