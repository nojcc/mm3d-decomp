/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Attack_Niw/z_en_attack_niw.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnAttackNiw_IsOnScreen is static (MM3D inlines it) and tests the 3DS top screen (400 by 240); its X test is
 * written as En_Pr2's, `!((screenPosX >= 0) && (screenPosX <= SCREEN_WIDTH))`, where mm has two compares.
 * EnAttackNiw_AimAtPlayer's timers are scaled for 30 frames a second (hopTimer 5, unkTimer25A 75,
 * randomAngleChangeTimer 150 and its test against 75, where mm has 3, 50, 100 and 50), and on the first landing
 * MM3D stores the wing rotations, targetRotX and targetRotY before the gravity and the two timers. */
#include "game/actors/En_Attack_Niw/z_en_attack_niw.h"

extern "C" {

static s32 EnAttackNiw_IsOnScreen(EnAttackNiw* self, PlayState* play) {
    s16 screenPosX;
    s16 screenPosY;

    Actor_SetFocus(&self->actor, self->targetHeight);
    Actor_GetScreenPos(play, &self->actor, &screenPosX, &screenPosY);

    if ((self->actor.projectedPos.z < -20.0f) || !((screenPosX >= 0) && (screenPosX <= SCREEN_WIDTH)) ||
        (screenPosY < 0) || (screenPosY > SCREEN_HEIGHT)) {
        return false;
    }
    return true;
}

void EnAttackNiw_AimAtPlayer(EnAttackNiw* self, PlayState* play) {
    if (!EnAttackNiw_IsOnScreen(self, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->hopTimer == 0) {
            self->hopTimer = 5;
            self->actor.velocity.y = 3.5f;
        }

        if (self->actor.gravity != -2.0f) { // first landing
            self->targetRightWingRotX = 0.0f;
            self->targetLeftWingRotX = 0.0f;
            self->targetRightWingRotZ = 0.0f;
            self->targetLeftWingRotZ = 0.0f;
            self->targetRightWingRotY = 14000.0f;
            self->targetLeftWingRotY = 14000.0f;
            self->targetRotX = 0.0f;
            self->targetRotY = self->actor.yawTowardsPlayer;
            self->actor.gravity = -2.0f;
            self->unkTimer25A = 75;
            self->randomAngleChangeTimer = 150;
        }
    }

    if (self->randomAngleChangeTimer == 75) {
        self->targetRotY = Rand_CenteredFloat(200.0f) + self->actor.yawTowardsPlayer;
    }

    Math_SmoothStepToS(&self->actor.world.rot.y, self->targetRotY, 2, self->rotStep, 0);
    Math_SmoothStepToS(&self->actor.world.rot.x, self->targetRotX, 2, self->rotStep, 0);
    Math_ApproachF(&self->rotStep, 10000.0f, 1.0f, 1000.0f);
    Math_ApproachF(&self->actor.speed, self->targetXZSpeed, 0.9f, 1.0f);

    if ((self->actor.gravity == -2.0f) && (self->unkTimer25A == 0) &&
        ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) || (self->randomAngleChangeTimer == 0))) {
        self->targetXZSpeed = 0.0f;
        self->actor.gravity = 0.0f;
        self->rotStep = 0.0f;
        self->targetRotX = self->actor.world.rot.x - 5000.0f;
        self->actionFunc = EnAttackNiw_FlyAway;

    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnAttackNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_SLOW_FORFLAPPING);
    } else {
        EnAttackNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_AND_WAVING);
    }
}
}
