/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Lightswitch/z_obj_lightswitch.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame counts: the
 * switch dims for 30 frames (mm's 20), and ObjLightSwitch_Enabled waits for 15 hits (mm's 10) and 19 frames (mm's
 * 13). ObjLightswitch_SetAction and ObjLightswitch_UpdateSwitchFlags are static because MM3D inlines them. */
#include "game/actors/Obj_Lightswitch/z_obj_lightswitch.h"

extern "C" {

#ifdef NON_MATCHING
static void ObjLightswitch_UpdateSwitchFlags(ObjLightswitch* self, PlayState* play, s32 set) {
    Actor* thisx = &self->actor;

    if (set) {
        Flags_SetSwitch(play, LIGHTSWITCH_GET_SWITCH_FLAG(thisx));
    } else {
        Flags_UnsetSwitch(play, LIGHTSWITCH_GET_SWITCH_FLAG(thisx));
    }
}

static void ObjLightswitch_SetAction(ObjLightswitch* self, ObjLightswitchSetupFunc setupFunc, u32 setState) {
    self->setupFunc = setupFunc;
    self->switchFlagSetType = setState;
    self->actionFunc = ObjLightswitch_PlayCinema;
}

#endif

void ObjLightSwitch_SetupDisabled(ObjLightswitch* self) {
    self->colorShiftTimer = 30;
    self->faceState = LIGHTSWITCH_FACE_WAKING;
    self->actionFunc = ObjLightSwitch_Disabled;
}

#ifdef NON_MATCHING
// 3 words off: the flip branch loads ObjLightswitch_PlayCinema with ObjLightSwitch_SetupDisabled and stores the
// action first, where the game stores the setup function first and loads the action after the flag.

void ObjLightSwitch_Enabled(ObjLightswitch* self, PlayState* play) {
    s32 actorType = LIGHTSWITCH_GET_TYPE(&self->actor);

    if (actorType == LIGHTSWITCH_TYPE_REGULAR) {
        // switch can be disabled outside of this actor by flag
        if (!Flags_GetSwitch(play, LIGHTSWITCH_GET_SWITCH_FLAG(&self->actor))) {
            ObjLightSwitch_SetupDisabled(self);
        }
    } else if (actorType == LIGHTSWITCH_TYPE_FLIP) {
        if (self->hitState >= 15) {
            self->hitState = 0;
            ObjLightswitch_SetAction(self, ObjLightSwitch_SetupDisabled, 0);
        }
    } else if (self->hitState == 0) {
        if (self->colorShiftTimer > 18) {
            ObjLightswitch_UpdateSwitchFlags(self, play, 0);
            ObjLightSwitch_SetupDisabled(self);
        } else {
            self->colorShiftTimer++;
        }
    } else {
        self->colorShiftTimer = 0;
    }
    self->edgeRot += self->edgeRotSpeed;
}
#endif
}
