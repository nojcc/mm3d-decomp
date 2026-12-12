/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dy_Extra/z_en_dy_extra.c.
 * EnDyExtra_WaitForTrigger. `this` is `self`. Once triggered the timer is 75, mm's 50. */
#include "game/actors/En_Dy_Extra/z_en_dy_extra.h"

extern "C" {

void EnDyExtra_WaitForTrigger(EnDyExtra* self, PlayState* play) {
    Math_ApproachF(&self->actor.gravity, 0.0f, 0.1f, 0.005f);

    if (self->actor.world.pos.y < -85.0f) {
        self->actor.velocity.y = 0.0f;
    }

    if ((self->timer == 0) && self->trigger) {
        self->timer = 75;
        self->actionFunc = EnDyExtra_Fall;
    }
}
}
