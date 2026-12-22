/* armcc 5.04 b82 matched TU. */
/* FUN_0030ecc4 (0x30ECC4): grows the light for its timer, then has it shrink. Written from the game's code. */
#include "z_demo_effect.h"

extern "C" {

void FUN_0030ecc4(DemoEffect* self, PlayState* play) {
    Actor_SetScale(&self->actor, (self->actor.scale.x * 0.63f + 0.4f / 3.0f) * (5.0f / 9.0f));
    self->timer++;
    if (self->timer >= 5) {
        self->actionFunc = DemoEffect_ShrinkLight;
    }
}
}
