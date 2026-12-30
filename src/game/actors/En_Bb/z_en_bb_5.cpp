/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bb/z_en_bb.c: EnBb_Attack and EnBb_FlyIdle, in their own unit so the matched functions in
 * the other units stay as they are. `this` is `self`. EnBb_UpdateStateForFlying and EnBb_CheckForWall are static: MM3D
 * inlines them. MM3D's: FUN_004cfab0 updates the skeleton (0x2708F0) and FUN_004cfac0 is the frame test, with a step of
 * 2/3 (0x270A08); bobPhase advances by 0x56F, mm's 0x826 (0x270950); flameScaleX steps to 0.8, mm's 1.0 (0x27096C); and
 * FUN_00503b04 is where mm calls Actor_WorldDistXZToPoint (0x270B28).
 * EnBb_SetupFUN_003bb468 is static and inlined in EnBb_FlyIdle, where mm calls EnBb_SetupAttack. It plays animation 3
 * once with a morph (0x55E660), sets maxSpeed to 0 (0x55E664) and flyHeightMod as mm's does (0x55E688), plays the laugh
 * (0x55E68C) and goes to FUN_003bb468 (0x55E694), which does the rest of mm's EnBb_SetupAttack when the animation is
 * over (0x3BB490 to 0x3BB510). */
#include "game/actors/En_Bb/z_en_bb.h"

extern "C" {

static void EnBb_UpdateStateForFlying(EnBb* self) {
    FUN_004cfab0(&self->skelAnime);
    if (self->actor.floorHeight > BGCHECK_Y_MIN) {
        Math_StepToF(&self->actor.world.pos.y, self->actor.floorHeight + self->flyHeightMod, 0.5f);
    }

    self->actor.world.pos.y += Math_CosS(self->bobPhase);
    self->bobPhase += 0x56F;
    Math_StepToF(&self->flameScaleY, 0.8f, 0.1f);
    Math_StepToF(&self->flameScaleX, 0.8f, 0.1f);
    EnBb_CheckForWall(self);
    Math_StepToF(&self->actor.speed, self->maxSpeed, 0.5f);
    Math_ApproachS(&self->actor.shape.rot.y, self->targetYRotation, 5, 0x3E8);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}

// MM3D's: morphs to animation 3, stops, laughs and goes to a state of its own, FUN_003bb468.
static void EnBb_SetupFUN_003bb468(EnBb* self) {
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)3, -2.0f);
    self->maxSpeed = 0.0f;
    self->flyHeightMod = (Math_CosS(self->bobPhase) * 10.0f) + 30.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_LAUGH);
    self->actionFunc = FUN_003bb468;
}

void EnBb_Attack(EnBb* self, PlayState* play) {
    self->targetYRotation = self->actor.yawTowardsPlayer;
    EnBb_UpdateStateForFlying(self);

    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_MOUTH);
    } else if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 7.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_WING);
    } else if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) && (Rand_ZeroOne() < 0.1f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_LAUGH);
    }

    self->timer--;

    if (((self->attackRange + 120.0f) < self->actor.xzDistToPlayer) || (self->timer == 0) ||
        (Player_GetMask(play) == PLAYER_MASK_STONE) || (FUN_00503b04(&self->actor, &self->actor.home.pos) > 400.0f)) {
        EnBb_SetupFlyIdle(self);
    }
}

void EnBb_FlyIdle(EnBb* self, PlayState* play) {
    EnBb_UpdateStateForFlying(self);

    if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_WING);
    } else if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) && (Rand_ZeroOne() < 0.1f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_LAUGH);
    }

    DECR(self->attackWaitTimer);
    self->timer--;

    if ((self->attackWaitTimer == 0) && (self->actor.xzDistToPlayer < self->attackRange) &&
        (Player_GetMask(play) != PLAYER_MASK_STONE)) {
        EnBb_SetupFUN_003bb468(self);
    } else if (self->timer == 0) {
        EnBb_SetupFlyIdle(self);
    }
}
}
