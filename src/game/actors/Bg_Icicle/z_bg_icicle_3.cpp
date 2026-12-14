/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Icicle/z_bg_icicle.c.
 * BgIcicle_Regrow, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. Once it has grown back to home, it waits and its velocity is 0. */
#include "game/actors/Bg_Icicle/z_bg_icicle.h"

extern "C" {

void BgIcicle_Regrow(BgIcicle* self, PlayState* play) {
    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y, 1.0f)) {
        self->actionFunc = BgIcicle_Wait;
        self->dyna.actor.velocity.y = 0.0f;
    }
}
}
