/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Warp_Tag/z_en_warp_tag.c.
 * EnWarpTag_WaitForPlayer in its own unit so it does not reschedule the matched functions in z_en_warp_tag.cpp.
 * The grotto path tail-calls Audio_PlaySfx_2(NA_SE_OC_SECRET_HOLE_OUT); mm plays that sound from GrottoReturn. */
#include "game/actors/En_Warp_Tag/z_en_warp_tag.h"

extern "C" {

void EnWarpTag_WaitForPlayer(EnWarptag* self, PlayState* play) {
    if (!Player_InCsMode(play) && (self->dyna.actor.xzDistToPlayer <= 30.0f) &&
        (self->dyna.actor.playerHeightRel <= 10.0f)) {
        if (WARPTAG_GET_INVISIBLE(&self->dyna.actor)) {
            Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_81);
            self->actionFunc = EnWarpTag_GrottoReturn;
            Audio_PlaySfx_2(NA_SE_OC_SECRET_HOLE_OUT);
        } else {
            Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_15);
            self->actionFunc = EnWarpTag_RespawnPlayer;
        }
    }
}
}
