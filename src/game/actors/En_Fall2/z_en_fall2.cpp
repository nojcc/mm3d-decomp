/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall2/z_en_fall2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnFall2_HandleCutscene has no Keyframe_UpdateFlex and no func_80C1B724 call, moves the actor with FUN_003f1b20
 * (mm: Cutscene_ActorTranslateAndYaw), and inlines func_80C1B8B4 and func_80C1B8F0 (static here), whose steps are
 * MM3D's: alphaLevel rises by 0.05 (mm 1/30) and falls by 1/45 (mm 0.1), and scale.x falls by 0.02 / 45 (mm
 * 20 * 0.0001). */
#include "game/actors/En_Fall2/z_en_fall2.h"

extern "C" {

static void func_80C1B8B4(EnFall2* self) {
    self->actor.draw = EnFall2_Draw;
    if (self->cueId == 1) {
        Actor_SetScale(&self->actor, 0.02f);
    }
}

static void func_80C1B8F0(EnFall2* self) {
    switch (self->cueId) {
        case 1:
            if (self->alphaLevel < 1.0f) {
                self->alphaLevel += 0.05f;
            } else {
                self->alphaLevel = 1.0f;
            }
            break;

        case 2:
            if (self->alphaLevel > 0.0f) {
                self->alphaLevel -= 1.0f / 45.0f;
                if (self->alphaLevel < 0.0f) {
                    self->alphaLevel = 0.0f;
                }
            }
            if (self->actor.scale.x > 0.0f) {
                self->actor.scale.x -= 0.02f / 45.0f;
                if (self->actor.scale.x < 0.0f) {
                    self->actor.scale.x = 0.0f;
                }
                self->actor.scale.z = self->actor.scale.x;
            }
            break;

        default:
            break;
    }
}

void EnFall2_HandleCutscene(EnFall2* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        FUN_003f1b20(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
        if (self->cueId != play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id) {
            self->cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id;
            func_80C1B8B4(self);
        }
        func_80C1B8F0(self);
        if (self->alphaLevel > 0.0f) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_MOON_LIGHT_PILLAR);
        }
    } else {
        self->actor.draw = NULL;
    }
}
}
