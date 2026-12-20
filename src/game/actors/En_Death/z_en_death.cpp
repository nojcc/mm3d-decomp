/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Death/z_en_death.c.
 * EnDeath_BatSwarm and EnDeath_IntroCutscenePart2. `this` is `self`. The skeleton update is FUN_004cfab0. The
 * approach starts at params >= 3 (mm's >= 5). The intro's timers are 63, 41 and -29 (mm's 42, 27 and -20); its
 * animation change is FUN_0046bf8c at play speed 1.0f (mm's 0.0f), after clearing skelAnime.unk_89. */
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

void EnDeath_BatSwarm(EnDeath* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 8, 0x1000, 0x100);
    FUN_004cfab0(&self->skelAnime);

    if (self->actor.params >= 3) {
        play->lightSettingOverride = 26;
        EnDeath_SetupApproachPlayer(self);
    }
}

#ifdef NON_MATCHING
// 8 words off: the game sets the event flag and then clears skelAnime.unk_89 in that order; armcc moves the zero
// up and forms &skelAnime after the animation index.
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))

static void EnDeath_SetupIntroCutscenePart3(EnDeath* self) {
    SET_EVENTINF(EVENTINF_INTRO_CS_WATCHED_GOMESS);
    self->skelAnime.unk_89 = false;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)11, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)11), ANIMMODE_ONCE, 0.0f);
    self->actor.scale.y = 0.01f;
    self->actor.shape.rot.y += 0x777F;
    Actor_PlaySfx(&self->actor, NA_SE_EN_DEATH_APPEAR);
    self->actionFunc = EnDeath_IntroCutscenePart3;
}

void EnDeath_IntroCutscenePart2(EnDeath* self, PlayState* play) {
    Camera* camera = Play_GetCamera(play, self->camId);

    if (self->actionTimer == 63) {
        Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_4);
    } else if (self->actionTimer == 41) {
        Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_123);
    }
    if (self->actionTimer <= 0) {
        if (self->actor.world.pos.y < (self->actor.home.pos.y + 400.0f) - 225.0f) {
            play->lightSettingOverride = 26;
        }
        Math_Vec3f_StepTo(&camera->eye, &self->camEyeTarget, self->camEyeSpeed);
        Math_Vec3f_StepTo(&camera->at, &self->camAtTarget, self->camAtSpeed);
        Play_SetCameraAtEye(play, self->camId, &camera->at, &camera->eye);
        if (Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 9.0f) != 0) {
            self->actionTimer--;
            if (self->actionTimer == -29) {
                EnDeath_SetupIntroCutscenePart3(self);
            }
        }
    } else {
        self->actionTimer--;
    }
    EnDeath_UpdateCoreVelocityAndRotation(self);
}
#endif
}
