/* armcc 5.04 b82 matched TU. */
/* FUN_0058ea60 (0x58EA60): walks on with a sound every 17 frames until its timer runs out. Written from the game's
 * code. */
#include "game/actors/En_Nwc/z_en_nwc.h"

extern "C" {

void FUN_0058ea60(EnNwc* self, PlayState* play) {
    if (DECR(self->stateTimer) == 0) {
        EnNwc_ToggleState(self);
    } else {
        if (self->stateTimer % 17 == 8) {
            Actor_PlaySfx(&self->actor, 0x10003EA);
        }
        if (self->actor.bgCheckFlags & 1) {
            self->actor.speed = 0.0f;
        } else {
            self->actor.speed = 2.0f;
        }
        self->actor.speed = 2.0f;
    }
}
}
