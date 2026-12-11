/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Eff_Kamejima_Wave/z_eff_kamejima_wave.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: mm's file-level
 * sVtxAlpha is PlayState's unk_CDDE, and after the sound func_80BCEC6C calls the seventh method of the animation at
 * its model's +0x94 (MM3D's model pointer at +0x204) with 0.0f, probably resetting the wave's animation.
 * func_80BCEBC0 scales the per-frame steps by 2/3: scale.y grows by scaleOffset * (2/3), scaleOffset and scale.x
 * step by 0.002f (mm's 0.003f), and shape.rot.x by 0x43 (mm's 0x64). */
#include "game/actors/Eff_Kamejima_Wave/z_eff_kamejima_wave.h"

extern "C" {

void func_80BCEC6C(EffKamejimaWave* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_480)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_480));
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_480)]->id == 2) {
            self->scaleOffset = 0.05f;
            self->actionFunc = func_80BCEBC0;
            self->actor.draw = EffKamejimaWave_Draw;
            play->unk_CDDE = 255;
            self->actor.shape.rot.x = 0;
            Actor_PlaySfx(&self->actor, NA_SE_EV_TORTOISE_WAKE_UP);
            self->model->unk_94->vfunc_18(0.0f);
        }
    } else {
        self->actor.draw = NULL;
    }
}

void func_80BCEBC0(EffKamejimaWave* self, PlayState* play) {
    self->actor.scale.y += self->scaleOffset * (2.0f / 3.0f);
    self->scaleOffset -= 0.002f;
    self->actor.shape.rot.x += 0x43;
    if (self->scaleOffset < 0.0f) {
        self->actor.scale.x += 0.002f;
    }
    if (self->scaleOffset < -0.01f) {
        self->scaleOffset = -0.01f;
    }
    if (self->actor.scale.y < 0.0f) {
        self->actor.scale.y = 0.0f;
        self->actor.scale.x = 0.2f;
        self->actionFunc = func_80BCEC6C;
        self->actor.draw = NULL;
    }
}
}
