/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Hakugin_Switch/z_bg_hakugin_switch.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Hakugin_Switch/z_bg_hakugin_switch.h"

extern "C" {

void func_80B165E0(BgHakuginSwitch* self, PlayState* play) {
    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y, 6.0f)) {
        func_80B16244(self, play);
    }
}
}
