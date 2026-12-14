/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_TowerOpening_Start in its own unit so it does not reschedule the matched functions in
 * z_obj_tokeidai.cpp. Cue 132's id 4, or the clock tower already opened, starts the raise. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

void ObjTokeidai_TowerOpening_Start(ObjTokeidai* self, PlayState* play) {
    if ((Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_132) &&
         (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_132)]->id == 4)) ||
        CHECK_WEEKEVENTREG(WEEKEVENTREG_CLOCK_TOWER_OPENED)) {
        self->actionFunc = ObjTokeidai_TowerOpening_RaiseTower;
    }
}
}
