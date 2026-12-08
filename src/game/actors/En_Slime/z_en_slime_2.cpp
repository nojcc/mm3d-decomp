/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Slime/z_en_slime.c:
 * EnSlime_MoveToHome and EnSlime_Land, which MM3D compiles calling EnSlime_SetupIdle and EnSlime_SetupTurnToPlayer
 * out of line (z_en_slime.cpp, where armcc inlines them). Bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's: EnSlime_MoveToHome oozes over a 36-frame cycle (mm's 24: sin of timer * pi/36, mm's
 * pi/24, and the timer resets to 36). EnSlime_SetupMoveToHome (static: MM3D inlines it) sets a timer of 36 (mm's 24).
 * EnSlime_Land (under NON_MATCHING) divides the timer by 8 (mm's 5), wobbles in steps of 2pi/8 (mm's 2pi/5) with each
 * scale term written (0.05f * scaleY) * cos where mm writes cos * (...), squashes while the timer is at most 22 (mm's
 * below 15) and turns to the player below a timer of 20 (mm's 12). EnSlime_Blink is static: MM3D inlines it.
 * Actor_WorldYawTowardPoint and Actor_WorldDistXZToPoint are FUN_004e81c4 and FUN_00503b04. */
#include "game/actors/En_Slime/z_en_slime.h"

extern "C" {

static void EnSlime_Blink(EnSlime* self) {
    if (self->eyeTexIndex != EN_SLIME_EYETEX_OPEN) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex == EN_SLIME_EYETEX_MAX) {
            self->eyeTexIndex = EN_SLIME_EYETEX_OPEN;
        }
    } else if (Rand_ZeroOne() < 0.05f) {
        self->eyeTexIndex = EN_SLIME_EYETEX_HALF;
    }
}

static void EnSlime_SetupMoveToHome(EnSlime* self) {
    self->timer = 36;
    self->idleRotY = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnSlime_MoveToHome;
}

void EnSlime_MoveToHome(EnSlime* self, PlayState* play) {
    f32 timerFactor;

    EnSlime_Blink(self);
    self->timer--;
    Math_ApproachS(&self->actor.shape.rot.y, self->idleRotY, 4, 0x400);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        // If hit wall, turn around.
        self->idleRotY = self->actor.wallYaw;
    } else {
        self->idleRotY = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    }

    timerFactor = fabsf(Math_SinF(self->timer * (M_PIf / 36)));
    Math_StepToF(&self->actor.scale.z, ((0.15f * timerFactor) + 1.0f) * 0.01f, 0.0002f);
    Math_StepToF(&self->actor.scale.x, (1.0f - (0.2f * timerFactor)) * 0.01f, 0.0002f);
    Math_StepToF(&self->actor.scale.y, (1.0f - (0.1f * timerFactor)) * 0.01f, 0.0002f);

    self->actor.speed = (0.8f * timerFactor) + 0.2f;
    self->actor.shape.rot.x = 0x800 * timerFactor;
    self->actor.world.rot.y = self->actor.shape.rot.y;

    // Reset timer for use calculating wobble/ooze amount for frame
    if (self->timer == 0) {
        self->timer = 36;
    }

    // Only return to idle once actor is close enough to home point.
    if (FUN_00503b04(&self->actor, &self->actor.home.pos) < (self->distLimit * 0.8f)) {
        EnSlime_SetupIdle(self);
    }
}

#ifdef NON_MATCHING
// scaleY and rotXZ take each other's VFP registers (s18 and s17; the game has s17 and s18).
void EnSlime_Land(EnSlime* self, PlayState* play) {
    f32 scaleY;
    f32 rotXZ;
    f32 scaleXZ;

    EnSlime_Blink(self);
    self->timer--;
    scaleY = ((self->timer / 8) + 1) * 1.6f;
    rotXZ = sqrtf(self->timer) * 0.2f;
    scaleXZ = (((0.05f * scaleY) * Math_CosF(self->timer * (2 * M_PIf / 8))) + 1.0f) * 0.01f;
    self->actor.scale.x = scaleXZ;
    self->actor.scale.z = scaleXZ;
    if (self->timer <= 22) {
        self->actor.scale.y = (1.0f - ((0.04f * scaleY) * Math_SinF(self->timer * (2 * M_PIf / 8)))) * 0.01f;
    }
    self->actor.shape.rot.x = Rand_CenteredFloat(0x200) * rotXZ;
    self->actor.shape.rot.z = Rand_CenteredFloat(0x200) * rotXZ;

    if (FUN_00503b04(&self->actor, &self->actor.home.pos) > self->distLimit) {
        EnSlime_SetupMoveToHome(self);
    } else if ((Player_GetMask(play) != PLAYER_MASK_STONE) && (self->actor.xzDistToPlayer < 280.0f) &&
               (self->timer < 20)) {
        EnSlime_SetupTurnToPlayer(self);
    } else if (self->timer == 0) {
        EnSlime_SetupIdle(self);
    }
}
#endif
}
