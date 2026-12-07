/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall/z_en_fall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: in
 * EnFall_StoppedOpenMouthMoon_PerformCutsceneActions the eye glow steps by 1 / 45.0f (mm's 1 / 30.0f, scaled to 30
 * frames a second), and a cue of 10 moves the moon with Cutscene_ActorTranslateAndYaw, then falls through into cue
 * 4's open-mouth draw (mm has no case 10). */
#include "game/actors/En_Fall/z_en_fall.h"

extern "C" {

void EnFall_StoppedOpenMouthMoon_PerformCutsceneActions(EnFall* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_133)) {
        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133)]->id) {
            case 3:
                if (self->eyeGlowIntensity == 0.0f) {
                    Actor_PlaySfx(&self->actor, NA_SE_EV_MOON_EYE_FLASH);
                }
                self->eyeGlowIntensity += 1 / 45.0f;
                if (self->eyeGlowIntensity > 1.0f) {
                    self->eyeGlowIntensity = 1.0f;
                }
                break;

            case 10:
                Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_133));
                // fallthrough
            case 4:
                self->actor.draw = EnFall_OpenMouthMoon_Draw;
                break;

            default:
                break;
        }
    }
}
}
