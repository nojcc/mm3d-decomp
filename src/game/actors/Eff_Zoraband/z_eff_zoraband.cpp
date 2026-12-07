/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Eff_Zoraband/z_eff_zoraband.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's step: the alpha rises
 * by 17 a frame (mm's 25). */
#include "game/actors/Eff_Zoraband/z_eff_zoraband.h"

extern "C" {

void EffZoraband_MikauFadeOut(EffZoraband* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_527)) {
        if ((EFFZORABAND_GET_F(&self->actor) + 2) ==
            play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_527)]->id) {
            self->stateFlags |= 2;
        }
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_527)]->id == 7) {
            self->actor.draw = NULL;
        } else {
            self->actor.draw = EffZoraband_Draw;
        }
    }
    if ((self->actor.home.rot.z != 0) && (self->actor.draw != NULL)) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_UFO_LIGHT_BEAM);
    }
    if (self->stateFlags & 2) {
        if (self->alpha < 240) {
            self->alpha += 17;
        } else {
            self->alpha = 255;
        }
    }
}
}
