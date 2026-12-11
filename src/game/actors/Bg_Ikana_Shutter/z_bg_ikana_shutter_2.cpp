/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Shutter/z_bg_ikana_shutter.c.
 * BgIkanaShutter_Init, in its own unit because it inlines func_80BD5828, which func_80BD5A18 calls out of line; the
 * helpers it inlines are static copies here. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's edits: Init makes the shutter's model with func_003B9C2C(actor, play, 20, 1) and loads
 * its collision mesh through FUN_00334434(actor, play, 3).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Ikana_Shutter/z_bg_ikana_shutter.h"

extern "C" {

static void func_80BD5828(BgIkanaShutter* self) {
    self->actionFunc = func_80BD5844;
    CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
}

static bool BgIkanaShutter_AllSwitchesPressed(BgIkanaShutter* self, PlayState* play) {
    return Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor)) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 1) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 2) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 3);
}

static void func_80BD599C(BgIkanaShutter* self) {
    self->actionFunc = func_80BD59C4;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 220.0f;
}

static void func_80BD5AE8(BgIkanaShutter* self) {
    self->actionFunc = func_80BD5B04;
    CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
}

static void BgIkanaShutter_SetupDoNothing(BgIkanaShutter* self) {
    self->actionFunc = BgIkanaShutter_DoNothing;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + -220.0f;
}

void BgIkanaShutter_Init(Actor* thisx, PlayState* play) {
    BgIkanaShutter* self = (BgIkanaShutter*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sBgIkanaShutterInitChain);
    self->model = func_003B9C2C(&self->dyna.actor, play, 20, 1);
    DynaPolyActor_Init(&self->dyna, 0);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 3));
    if (!BGIKANASHUTTER_GET_100(&self->dyna.actor)) {
        if (BgIkanaShutter_AllSwitchesPressed(self, play)) {
            func_80BD599C(self);
            return;
        }
        func_80BD5828(self);
        return;
    }
    if (Flags_GetClear(play, self->dyna.actor.room)) {
        BgIkanaShutter_SetupDoNothing(self);
        return;
    }
    func_80BD5AE8(self);
}
}
