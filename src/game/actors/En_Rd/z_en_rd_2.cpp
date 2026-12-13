/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rd/z_en_rd.c.
 * EnRd_TurnAwayAndShakeHead, in its own unit so the one-caller statics in z_en_rd.cpp stay inlined.
 * MM3D's: it walks home once the shake timer passes 90, where mm's test is 60; the amplitude still
 * divides by 60. The walk setup clears unk_281, and the animation is index 15 through FUN_0046bf8c.
 * The skeleton update is FUN_004cfab0. */
#include "game/actors/En_Rd/z_en_rd.h"

extern "C" {

static void EnRd_SetupWalkToHome(EnRd* self, PlayState* play) {
    s32 endFrame = FUN_00240c08(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_WALK);

    self->skeleton.unk_89 = 0;
    FUN_0046bf8c(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_WALK, 0.5f, 0.0f, endFrame,
                 ANIMMODE_LOOP_INTERP, -4.0f);
    self->action = EN_RD_ACTION_WALKING_TO_HOME;
    self->actionFunc = EnRd_WalkToHome;
}

#ifdef NON_MATCHING
// 23 off, same length. The walk-home test is 90 and the amplitude still divides by 60. The timer's
// store and the zero written to skeleton.unk_89 are in different registers from the game.
void EnRd_TurnAwayAndShakeHead(EnRd* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.world.rot.y, BINANG_ROT180(self->actor.yawTowardsPlayer), 5, 0xDAC, 0xC8);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (self->headShakeTimer > 90) {
        EnRd_SetupWalkToHome(self, play);
        self->headShakeTimer = 0;
    } else {
        self->headRotY = Math_SinS(self->headShakeTimer * 4000) * (0x256F * ((60 - self->headShakeTimer) / 60.0f));
        FUN_004cfab0(&self->skeleton.skelAnime);
        self->headShakeTimer++;
    }
}
#endif

static void EnRd_SetupAttemptPlayerFreeze(EnRd* self) {
    self->action = EN_RD_ACTION_ATTEMPTING_PLAYER_STUN;
    self->actionFunc = EnRd_AttemptPlayerFreeze;
}

static void EnRd_SetupStandUp(EnRd* self) {
    self->skeleton.unk_89 = 0;
    FUN_00515538(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_STAND_UP, -4.0f);
    self->action = EN_RD_ACTION_STANDING_UP;
    self->actionFunc = EnRd_StandUp;
}

#ifdef NON_MATCHING
// 30 off, same length. The look-back change clears skeleton.unk_89 and tails into FUN_0046bf8c. The velocity
// and the zero written to skeleton.unk_89 are held in different registers from the game.
void EnRd_EndPirouetteWhenPlayerIsClose(EnRd* self, PlayState* play) {
    FUN_004cfab0(&self->skeleton.skelAnime);
    if ((play->gameplayFrames & 0x5F) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_CRY);
    }

    self->actor.world.rot.y -= self->pirouetteAngularVelocity;
    self->actor.shape.rot.y = self->actor.world.rot.y;

    self->pirouetteAngularVelocity -= 0x64;
    if ((self->pirouetteAngularVelocity < 0x834) && (self->pirouetteAngularVelocity >= 0x7D0)) {
        self->skeleton.unk_89 = 0;
        FUN_0046bf8c(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_LOOK_BACK, 0.0f, 0.0f, 19.0f,
                     ANIMMODE_ONCE, -10.0f);
    } else if (self->pirouetteAngularVelocity < 0x3E8) {
        if ((EN_RD_GET_TYPE(&self->actor) != EN_RD_TYPE_CRYING) && (!self->isMourning)) {
            EnRd_SetupAttemptPlayerFreeze(self);
        } else {
            EnRd_SetupStandUp(self);
        }
    }
}
#endif
}
