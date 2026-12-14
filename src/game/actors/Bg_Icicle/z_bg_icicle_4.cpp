/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Icicle/z_bg_icicle.c.
 * FUN_002faf1c, mm's BgIcicle_Wait, in its own unit. Another game copy shares the code shape, so the name is FUN_.
 * The shiver wait is 15 frames; mm's 10, scaled by 1.5 for 30 fps. `this` is `self`. */
#include "game/actors/Bg_Icicle/z_bg_icicle.h"

extern "C" {

void FUN_002faf1c(BgIcicle* self, PlayState* play) {
    if (self->dyna.actor.xzDistToPlayer < 60.0f) {
        self->shiverTimer = 15;
        self->actionFunc = BgIcicle_Shiver;
    }
}
}
