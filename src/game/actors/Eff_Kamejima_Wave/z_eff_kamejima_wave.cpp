/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Eff_Kamejima_Wave/z_eff_kamejima_wave.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: mm's file-level
 * sVtxAlpha is PlayState's unk_CDDE, and after the sound func_80BCEC6C sets its model's animation
 * (MM3D's model pointer at +0x204) back to frame 0, as func_80BCEDE0 does at the end of its cue.
 * func_80BCEBC0 scales the per-frame steps by 2/3: scale.y grows by scaleOffset * (2/3), scaleOffset and scale.x
 * step by 0.002f (mm's 0.003f), and shape.rot.x by 0x43 (mm's 0x64).
 * func_80BCED34 scales its per-frame steps by 2/3 (0x2AA648-0x2AA65C), turns shape.rot.x by 0x5D (mm's 0x8C), clamps
 * scaleOffset to -0.0f (0x80000000 at 0x2AA6D0; mm writes 0), and counts unk_CDDE down by 3 (mm's 4) and sets it to 0
 * at the end (0x2AA6BC). */
#include "game/actors/Eff_Kamejima_Wave/z_eff_kamejima_wave.h"
#include "grezzo/anim_player_factories.h"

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
            self->model->skelPlayer->SetFrame(0.0f);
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

void func_80BCED34(EffKamejimaWave* self, PlayState* play) {
    self->actor.scale.y += self->scaleOffset * (2.0f / 3.0f);
    self->scaleOffset -= 0.002f * (2.0f / 3.0f);
    self->actor.shape.rot.x += 0x5D;
    if (self->scaleOffset < 0.0f) {
        self->actor.scale.x += 0.002f * (2.0f / 3.0f);
    }
    if (self->scaleOffset < 0.0f) {
        self->scaleOffset = -0.0f;
    }
    if (play->unk_CDDE >= 3) {
        play->unk_CDDE -= 3;
    } else {
        self->actor.scale.y = 0.0f;
        self->actionFunc = func_80BCEDE0;
        self->actor.draw = NULL;
        play->unk_CDDE = 0;
    }
}

void func_80BCEDE0(EffKamejimaWave* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_502)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_502));
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_502)]->id == 2) {
            self->scaleOffset = 0.03f;
            self->actor.scale.x = 0.35f;
            self->actionFunc = func_80BCED34;
            self->actor.draw = EffKamejimaWave_Draw;
            self->actor.shape.rot.x = 0;
            self->model->skelPlayer->SetFrame(0.0f);
        }
    } else {
        self->actor.draw = NULL;
    }
}
}
