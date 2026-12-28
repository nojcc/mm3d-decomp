/* armcc 5.04 b82 matched TU. */
/* FUN_00385a30 (0x385A30): shrinks by three a frame with a sound, and removes itself after 90 frames. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/Demo_Effect/z_demo_effect.h"

extern "C" {

void FUN_00385a30(DemoEffect* self, PlayState* play) {
    self->timer++;
    if (self->timer <= 90) {
        self->alpha = self->alpha > 3 ? self->alpha - 3 : 0;
        Actor_PlaySfx_FlaggedCentered2(&self->actor, 0x10002F3);
    } else {
        Actor_Kill(&self->actor);
    }
}
}
