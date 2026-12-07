/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Switch/z_obj_switch.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and DynaPolyActor_IsPlayerOnTop
 * as FUN_004ec7dc; ObjSwitch_SetFloorSwitchSnapPlayerState and ObjSwitch_TryPlayCutsceneInit are static because
 * MM3D inlines them. */
#include "game/actors/Obj_Switch/z_obj_switch.h"

extern "C" {

static void ObjSwitch_SetFloorSwitchSnapPlayerState(ObjSwitch* self, s32 state) {
    if (FUN_004ec7dc(&self->dyna)) {
        self->floorSwitchPlayerSnapState = state;
    }
}

static void ObjSwitch_TryPlayCutsceneInit(ObjSwitch* self, PlayState* play, ObjSwitchSetupActionFunc actionFunc,
                                          s32 nextSwitchFlagState) {
    self->setupFunc = actionFunc;
    self->nextSwitchFlagState = nextSwitchFlagState;
    self->actionFunc = ObjSwitch_TryPlayCutscene;
}

void ObjSwitch_LargeFloorSwitchPushDownInit(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_LargeFloorSwitchPushDown;
}

void ObjSwitch_LargeFloorSwitchUp(ObjSwitch* self, PlayState* play) {
    s32 subType = OBJ_SWITCH_GET_SUBTYPE(&self->dyna.actor);

    if (subType == OBJSWITCH_SUBTYPE_ONCE) {
        if (DynaPolyActor_IsHeavySwitchPressed(&self->dyna)) {
            ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
            ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_LargeFloorSwitchPushDownInit, true);
        }
    } else if (subType == OBJSWITCH_SUBTYPE_RESET) {
        if (DynaPolyActor_IsHeavySwitchPressed(&self->dyna)) {
            ObjSwitch_SetFloorSwitchSnapPlayerState(self, 1);
            ObjSwitch_TryPlayCutsceneInit(self, play, ObjSwitch_LargeFloorSwitchPushDownInit, true);
        }
    } else if (subType == OBJSWITCH_SUBTYPE_RESET_INVERTED && DynaPolyActor_IsHeavySwitchPressed(&self->dyna)) {
        ObjSwitch_SetFloorSwitchSnapPlayerState(self, 2);
        ObjSwitch_SetSwitchFlagState(self, play, false);
        ObjSwitch_LargeFloorSwitchPushDownInit(self);
    }
}
}
