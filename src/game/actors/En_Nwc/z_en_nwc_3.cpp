/* armcc 5.04 b82 matched TU. */
/* FUN_002ac9c0 (0x2AC9C0): walks on for its timer with a sound every 17 frames, then changes state. Written from the
 * game's code. */
#include "z_en_nwc.h"

extern "C" {

void FUN_002ac9c0(EnNwc* self, PlayState* play) {
    if (DECR(self->stateTimer) == 0) {
        EnNwc_ToggleState(self);
    } else {
        if (self->stateTimer % 17 == 8) {
            Actor_PlaySfx(&self->actor, 0x10003EA);
        }
        self->actor.speed = 2.0f;
        if (self->actor.bgCheckFlags & 8) {
            EnNwc_ToggleState(self);
        }
    }
}
}
