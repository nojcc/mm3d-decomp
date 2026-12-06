/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Wturn/z_obj_wturn.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, the scene id, which is
 * PlayState.sceneNum here, and the second argument MM3D's CutsceneManager_Queue takes (include/functions.h);
 * ObjWturn_TriggerInversion is static here because MM3D inlines it. */
#include "game/actors/Obj_Wturn/z_obj_wturn.h"

extern "C" {

static void ObjWturn_TriggerInversion(ObjWturn* self) {
    CutsceneManager_Queue(self->actor.csId, 1);
    self->actionFunc = ObjWturn_AwaitInversion;
}

void ObjWturn_Idle(ObjWturn* self, PlayState* play) {
    if ((play->msgCtx.ocarinaMode >= OCARINA_MODE_WARP_TO_GREAT_BAY_COAST) &&
        (play->msgCtx.ocarinaMode <= OCARINA_MODE_WARP_TO_ENTRANCE)) {
        Flags_UnsetSwitch(play, OBJWTURN_GET_SWITCH_FLAG(&self->actor));
        Actor_Kill(&self->actor);
        return;
    }

    if ((Flags_GetSwitch(play, OBJWTURN_GET_SWITCH_FLAG(&self->actor)) && (play->sceneNum == SCENE_F40)) ||
        (!Flags_GetSwitch(play, OBJWTURN_GET_SWITCH_FLAG(&self->actor)) && (play->sceneNum == SCENE_F41))) {
        ObjWturn_TriggerInversion(self);
    }
}
}
