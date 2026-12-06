/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Shutter/z_bg_ikana_shutter.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Ikana_Shutter/z_bg_ikana_shutter.h"

extern "C" {

static void BgIkanaShutter_SetupDoNothing(BgIkanaShutter* self) {
    self->actionFunc = BgIkanaShutter_DoNothing;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + -220.0f;
}

void func_80BD5BD8(BgIkanaShutter* self, PlayState* play) {
    Math_StepToF(&self->dyna.actor.velocity.y, 4.0f, 0.5f);
    if (Math_SmoothStepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + -220.0f, 0.5f,
                           self->dyna.actor.velocity.y, 1.0f) < 0.5f) {
        BgIkanaShutter_SetupDoNothing(self);
    }
}
}
