/* armcc 5.04 b82 matched TU. */
/* FUN_0055d560 (0x55D560): slows to a stop, eases its neck back and waits again when its timer runs out. Written from
 * the game's code. */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void FUN_0055d560(EnKnight* self, PlayState* play) {
    if ((self->timers[1] > 0) && (self->timers[1] < 35)) {
        if (self->timers[1] == 1) {
            play->unk_D880 = NULL;
        } else {
            play->unk_D880 = &self->actor;
        }
    }
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
    if (self->timers[0] >= 30) {
        self->neckYawTarget = 0;
    }
    if (self->timers[0] == 0) {
        EnKnight_SetupWait(self, play);
    }
}
}
