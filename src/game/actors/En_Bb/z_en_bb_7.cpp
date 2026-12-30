/* armcc 5.04 b82 matched TU. */
/* FUN_003bb468 (0x3BB468), MM3D only: the state that EnBb_FlyIdle goes to (0x55E694). When the animation is over it
 * does the rest of mm's EnBb_SetupAttack, and every frame it faces the player, plays the wing sound and
 * flies as mm's EnBb_Attack does, the sound ahead of the flight (0x3BB52C to 0x3BB560) and without mm's other sounds,
 * its timer or its way back to EnBb_FlyIdle.
 * From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bb/z_en_bb.c: EnBb_SetupAttack, EnBb_Attack and EnBb_UpdateStateForFlying. `this` is
 * `self`. EnBb_SetupAttack is static: MM3D inlines it. The part of mm's that MM3D runs before this state is
 * EnBb_SetupFUN_003bb468 in z_en_bb_5.cpp.
 * MM3D's: FUN_004cfab0 says when the animation is over (0x3BB478) and FUN_00512ba4 sets animation 1 where mm loops the
 * attack animation (0x3BB49C); the timer is scaled by 3/2 and rounded (0x3BB4A0 to 0x3BB4D4); FUN_004cfac0 is the
 * frame test, on frames 4 and 7 with a step of 2/3, and plays the wing sound (0x3BB514 to 0x3BB560); bobPhase advances
 * by 0x56F, mm's 0x826 (0x3BB5B8); flameScaleX steps to 0.8, mm's 1.0 (0x3BB5E0); the turn step is 0x1388, mm's 0x3E8
 * (0x3BB640). */
#include "game/actors/En_Bb/z_en_bb.h"

extern "C" {

// mm's EnBb_SetupAttack, which MM3D runs here, when the animation is over.
static void EnBb_SetupAttack(EnBb* self) {
    FUN_00512ba4(&self->skelAnime, 1);
    self->timer = ((s32)Rand_ZeroFloat(20.0f) + 60) * 3.0f / 2.0f + 0.5f;
    self->flyHeightMod = (Math_CosS(self->bobPhase) * 10.0f) + 30.0f;
    self->targetYRotation = self->actor.yawTowardsPlayer;
    self->maxSpeed = Rand_ZeroFloat(1.5f) + 4.0f;
    self->actionFunc = EnBb_Attack;
}

void FUN_003bb468(EnBb* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        EnBb_SetupAttack(self);
    }

    self->targetYRotation = self->actor.yawTowardsPlayer;

    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 7.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_WING);
    }

    if (self->actor.floorHeight > BGCHECK_Y_MIN) {
        Math_StepToF(&self->actor.world.pos.y, self->actor.floorHeight + self->flyHeightMod, 0.5f);
    }

    self->actor.world.pos.y += Math_CosS(self->bobPhase);
    self->bobPhase += 0x56F;
    Math_StepToF(&self->flameScaleY, 0.8f, 0.1f);
    Math_StepToF(&self->flameScaleX, 0.8f, 0.1f);
    EnBb_CheckForWall(self);
    Math_StepToF(&self->actor.speed, self->maxSpeed, 0.5f);
    Math_ApproachS(&self->actor.shape.rot.y, self->targetYRotation, 5, 0x1388);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
}
