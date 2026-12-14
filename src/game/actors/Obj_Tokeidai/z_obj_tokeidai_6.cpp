/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_TerminaFieldWalls_Idle, in its own unit so it does not reschedule the matched functions in
 * z_obj_tokeidai.cpp. `this` is `self`. Cue 132's id 1 starts the collapse. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

void ObjTokeidai_TerminaFieldWalls_Idle(ObjTokeidai* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_132) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_132)]->id == 1)) {
        self->actionFunc = ObjTokeidai_TerminaFieldWalls_Collapse;
    }
}
}
