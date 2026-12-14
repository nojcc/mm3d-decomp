/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Effect/z_demo_effect.c.
 * DemoEffect_ShrinkLight. `this` is `self`. The scale step is 0.02 at 30 frames a second. */
#include "game/actors/Demo_Effect/z_demo_effect.h"

extern "C" {

void DemoEffect_ShrinkLight(DemoEffect* self, PlayState* play) {
    Actor_SetScale(&self->actor, self->actor.scale.x - 0.02f * 2.0f / 3.0f);

    self->timer++;
    if (self->actor.scale.x < 0.02f) {
        Actor_Kill(&self->actor);
    }
}
}
