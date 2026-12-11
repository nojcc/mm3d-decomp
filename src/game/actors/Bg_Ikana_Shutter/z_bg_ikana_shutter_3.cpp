/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Shutter/z_bg_ikana_shutter.c:
 * func_80BD59C4. Its own static copies of BgIkanaShutter_AllSwitchesPressed and func_80BD59F8, so
 * z_bg_ikana_shutter_2.cpp's Init keeps inlining its own. Body as mm's but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d. While the player is within 80, it sets bit 11 of FUN_00169074's object through FUN_00611c50
 * and FUN_00169118. */
#include "game/actors/Bg_Ikana_Shutter/z_bg_ikana_shutter.h"

extern "C" {

static bool BgIkanaShutter_AllSwitchesPressed(BgIkanaShutter* self, PlayState* play) {
    return Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor)) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 1) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 2) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 3);
}

static void func_80BD59F8(BgIkanaShutter* self) {
    self->actionFunc = func_80BD5A18;
    self->dyna.actor.velocity.y = -23.0f;
}

void func_80BD59C4(BgIkanaShutter* self, PlayState* play) {
    if (self->dyna.actor.xzDistToPlayer < 80.0f) {
        void* base = FUN_00169074();

        if (FUN_00611c50(base, 0, 11) == 0) {
            FUN_00169118(base, 0, 11, 1);
        }
    }
    if (!BgIkanaShutter_AllSwitchesPressed(self, play)) {
        func_80BD59F8(self);
    }
}
}
