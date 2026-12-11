/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Shutter/z_bg_ikana_shutter.c.
 * func_80BD5844 in its own unit: it inlines BgIkanaShutter_AllSwitchesPressed and func_80BD5878, and the switch
 * helper is already a static in z_bg_ikana_shutter_2.cpp. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Ikana_Shutter/z_bg_ikana_shutter.h"

extern "C" {

static bool BgIkanaShutter_AllSwitchesPressed(BgIkanaShutter* self, PlayState* play) {
    return Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor)) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 1) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 2) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 3);
}

void func_80BD5844(BgIkanaShutter* self, PlayState* play) {
    if (BgIkanaShutter_AllSwitchesPressed(self, play)) {
        CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
        self->actionFunc = func_80BD5894;
    }
}
}
