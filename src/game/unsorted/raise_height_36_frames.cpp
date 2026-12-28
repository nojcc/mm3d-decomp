/* armcc 5.04 b82 matched TU. */
/* FUN_00312638 (0x312638): raises the actor's height for 36 frames. Written from the game's code. */
#include "global.h"
#include "game/actors/Demo_Effect/z_demo_effect.h"

extern "C" {

void FUN_00312638(DemoEffect* self, PlayState* play) {
    Actor_PlaySfx_FlaggedCentered2(&self->actor, 0x010002F3);
    if (self->timer != 36) {
        self->timer++;
        self->height = (f32)(self->timer * self->timer) * 4.0f / 1296.0f;
    } else {
        self->actionFunc = FUN_00385a30;
        self->timer = 0;
    }
}
}
