/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Opstage/z_dm_opstage.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Dm_Opstage/z_dm_opstage.h"

extern "C" {

void DmOpstage_HandleCutscene(DmOpstage* self, PlayState* play) {
    s32 cueChannel;

    if (DMOPSTAGE_GET_TYPE(&self->dyna.actor) == DMOPSTAGE_TYPE_GROUND) {
        if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_115)) {
            cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_115);
            if (play->csCtx.actorCues[cueChannel]->id == 2) {
                self->dyna.actor.scale.x = 0.075f;
                self->dyna.actor.scale.z = 0.3f;
            } else {
                self->dyna.actor.scale.x = 0.1f;
                self->dyna.actor.scale.z = 0.1f;
            }
            Cutscene_ActorTranslateAndYaw(&self->dyna.actor, play, cueChannel);
        }
    } else if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_116 + DMOPSTAGE_GET_CUE_TYPE_OFFSET(&self->dyna.actor))) {
        Cutscene_ActorTranslateAndYaw(
            &self->dyna.actor, play,
            Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_116 + DMOPSTAGE_GET_CUE_TYPE_OFFSET(&self->dyna.actor)));
    }
}
}
