/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Switch/z_obj_switch.c:
 * ObjSwitch_FloorSwitchRiseUp, ObjSwitch_EyeSwitchOpening, ObjSwitch_CrystalSwitchTurnOff and
 * ObjSwitch_LargeFloorSwitchRiseUp, which call ObjSwitch_FloorSwitchUpInit, ObjSwitch_EyeSwitchOpenInit,
 * ObjSwitch_CrystalSwitchOffInit and ObjSwitch_LargeFloorSwitchUpInit (z_obj_switch.cpp) out of line, where armcc
 * would inline them in one unit. Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and
 * MM3D's: ObjSwitch_StopCutscene takes the actor (`&self->dyna.actor`) and casts it, where mm's takes ObjSwitch*;
 * ObjSwitch_CrystalUpdateTimer, ObjSwitch_StopCutscene, ObjSwitch_PlayFootSwitchSfx and
 * ObjSwitch_PlayDiamondSwitchSfx are static because MM3D inlines them (z_obj_switch.cpp has its own); the crystal
 * switch's disable timer is 15 (mm's 10, scaled for 30 frames a second); NA_SE_EV_FOOT_SWITCH and
 * NA_SE_EV_DIAMOND_SWITCH are MM3D's ids.
 */
#include "game/actors/Obj_Switch/z_obj_switch.h"

extern "C" {

static void ObjSwitch_CrystalUpdateTimer(ObjSwitch* self) {
    self->crystalAnimTimer++;
}

static void ObjSwitch_StopCutscene(Actor* thisx) {
    ObjSwitch* self = (ObjSwitch*)thisx;

    if (self->isPlayingCutscene) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        self->isPlayingCutscene = false;
    }
}

static void ObjSwitch_PlayFootSwitchSfx(ObjSwitch* self) {
    if (self->sfxTimer <= 0) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_FOOT_SWITCH);
    }
}

static void ObjSwitch_PlayDiamondSwitchSfx(ObjSwitch* self) {
    if (self->sfxTimer <= 0) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_DIAMOND_SWITCH);
    }
}

void ObjSwitch_FloorSwitchRiseUp(ObjSwitch* self, PlayState* play) {
    self->dyna.actor.scale.y += 0.0495f;
    if (self->floorSwitchUpScale <= self->dyna.actor.scale.y) {
        ObjSwitch_PlayFootSwitchSfx(self);
        ObjSwitch_StopCutscene(&self->dyna.actor);
        ObjSwitch_FloorSwitchUpInit(self);
    }
}

void ObjSwitch_EyeSwitchOpening(ObjSwitch* self, PlayState* play) {
    self->eyeTexIndex--;
    if (self->eyeTexIndex <= 0) {
        ObjSwitch_StopCutscene(&self->dyna.actor);
        ObjSwitch_PlayFootSwitchSfx(self);
        ObjSwitch_EyeSwitchOpenInit(self);
    }
}

void ObjSwitch_CrystalSwitchTurnOff(ObjSwitch* self, PlayState* play) {
    s32 switchHit = (self->colliderJntSph.base.acFlags & AC_HIT) != 0;

    if (switchHit) {
        self->disableCrystalSwitchTimer = 15;
    }
    ObjSwitch_StopCutscene(&self->dyna.actor);
    ObjSwitch_CrystalUpdateTimer(self);
    ObjSwitch_PlayDiamondSwitchSfx(self);
    ObjSwitch_CrystalSwitchOffInit(self);
}

void ObjSwitch_LargeFloorSwitchRiseUp(ObjSwitch* self, PlayState* play) {
    self->dyna.actor.scale.y += 0.074250005f;
    if (self->dyna.actor.scale.y >= 0.2475f) {
        ObjSwitch_PlayFootSwitchSfx(self);
        ObjSwitch_StopCutscene(&self->dyna.actor);
        ObjSwitch_LargeFloorSwitchUpInit(self);
    }
}
}
