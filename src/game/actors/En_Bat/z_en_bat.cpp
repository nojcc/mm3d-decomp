/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bat/z_en_bat.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the bat has a
 * skeleton, so EnBat_StepAnimation updates it and plays the flap sound on frame 4 (FUN_0022dc60), the dive timer is 450
 * (mm's 300), mm's file-level sNumberAttacking is PlayState.unk_CEC0 (so EnBat_SetupDiveAttack takes play), mm's
 * `home.y + 100 < world.y` is written `world.y > home.y + 100`, and the dive setup sets the speed first.
 * EnBat_StepAnimation and EnBat_SetupDiveAttack are static (MM3D inlines them). */
#include "game/actors/En_Bat/z_en_bat.h"

extern "C" {

static void EnBat_StepAnimation(EnBat* self) {
    self->skelAnime.playSpeed = 1.0f;
    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 4.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BAT_FLY);
    }
}

static void EnBat_SetupDiveAttack(EnBat* self, PlayState* play) {
    self->actor.speed = 4.0f;
    self->collider.base.atFlags |= AT_ON;
    self->timer = 450;
    play->unk_CEC0++;
    self->actionFunc = EnBat_DiveAttack;
}

void EnBat_FlyIdle(EnBat* self, PlayState* play) {
    s32 finishedRotStep;

    EnBat_StepAnimation(self);

    finishedRotStep = Math_ScaledStepToS(&self->actor.shape.rot.y, self->yawTarget, 0x300);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WALL;
        self->yawTarget = self->actor.wallYaw;
    } else if (Math3D_Dist2DSq(self->actor.world.pos.x, self->actor.world.pos.z, self->actor.home.pos.x,
                               self->actor.home.pos.z) > SQ(300.0f)) {
        self->yawTarget = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    } else if (finishedRotStep && (Rand_ZeroOne() < 0.015f)) {
        self->yawTarget =
            self->actor.shape.rot.y + (((s32)(0x1000 * Rand_ZeroOne()) + 0x1000) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1));
    }

    finishedRotStep = Math_ScaledStepToS(&self->actor.shape.rot.x, self->pitchTarget, 0x100);

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.depthInWater > -40.0f)) {
        self->pitchTarget = -0x1000;
    } else if (self->actor.world.pos.y < (self->actor.home.pos.y - 100.0f)) {
        self->pitchTarget = -((s32)(0x800 * Rand_ZeroOne()) + 0x800);
    } else if (self->actor.world.pos.y > (self->actor.home.pos.y + 100.0f)) {
        self->pitchTarget = (s32)(0x800 * Rand_ZeroOne()) + 0x800;
    } else if ((finishedRotStep) && (Rand_ZeroOne() < 0.015f)) {
        self->pitchTarget += (s16)(((s32)(0x400 * Rand_ZeroOne()) + 0x400) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1));
        self->pitchTarget = CLAMP(self->pitchTarget, -0x1000, 0x1000);
    }

    if (self->timer != 0) {
        self->timer--;
    }
    if ((self->actor.xzDistToPlayer < 300.0f) && (self->timer == 0) && (Player_GetMask(play) != PLAYER_MASK_STONE) &&
        (play->unk_CEC0 < BAD_BAT_MAX_NUMBER_ATTACKING) &&
        (!(self->paramFlags & BAD_BAT_PARAMFLAG_CHECK_HEIGHTREL) || (fabsf(self->actor.playerHeightRel) < 150.0f))) {
        EnBat_SetupDiveAttack(self, play);
    }
}
}
