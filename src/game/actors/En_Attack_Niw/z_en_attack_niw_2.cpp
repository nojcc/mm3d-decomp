/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Attack_Niw/z_en_attack_niw.c:
 * EnAttackNiw_EnterViewFromOffscreen. It calls EnAttackNiw_AnimateWingHead out of line, where one unit would
 * inline it. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. The flying timer is 15
 * (mm 10, x3/2). */
#include "game/actors/En_Attack_Niw/z_en_attack_niw.h"

extern "C" {

#ifdef NON_MATCHING
// 218 words off: VFP registers in the view offset (the game keeps the eye and at in other s registers and stores
// flightTarget with two vstr; armcc uses one VSTM), and the wall and ground branches change to animation 2 where
// mm does not.

void EnAttackNiw_EnterViewFromOffscreen(EnAttackNiw* self, PlayState* play) {
    s16 screenPosX;
    s16 screenPosY;
    Vec3f viewOffset;
    Vec3f flightTarget;

    self->actor.speed = 10.0f;

    viewOffset.x = self->randomTargetCenterOffset.x + play->view.at.x - play->view.eye.x;
    viewOffset.y = self->randomTargetCenterOffset.y + play->view.at.y - play->view.eye.y;
    viewOffset.z = self->randomTargetCenterOffset.z + play->view.at.z - play->view.eye.z;

    flightTarget.x = play->view.at.x + viewOffset.x;
    flightTarget.y = play->view.at.y + viewOffset.y;
    flightTarget.z = play->view.at.z + viewOffset.z;

    self->targetRotY = Math_Vec3f_Yaw(&self->actor.world.pos, &flightTarget);
    self->targetRotX = Math_Vec3f_Pitch(&self->actor.world.pos, &flightTarget) * -1.0f;

    Math_SmoothStepToS(&self->actor.world.rot.y, self->targetRotY, 5, self->rotStep, 0);
    Math_SmoothStepToS(&self->actor.world.rot.x, self->targetRotX, 5, self->rotStep, 0);
    Math_ApproachF(&self->rotStep, 5000.0f, 1.0f, 100.0f);

    Actor_SetFocus(&self->actor, self->targetHeight);
    Actor_GetScreenPos(play, &self->actor, &screenPosX, &screenPosY);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->targetRotY = self->actor.yawTowardsPlayer;
        self->targetRotX = self->actor.world.rot.x - 3000.0f;
        self->hopTimer = 0;
        self->randomAngleChangeTimer = 100;
        self->rotStep = 0.0f;
        self->targetLeftWingRotX = 0.0f;
        self->targetRightWingRotX = 0.0f;
        self->unkTimer250 = self->hopTimer;
        self->unusedTimer24E = self->hopTimer;
        self->unkTimer24C = self->hopTimer;
        self->actor.gravity = -0.2f;
        self->targetHeadRotZ = 0.0f;
        self->actionFunc = EnAttackNiw_AimAtPlayer;
        self->targetXZSpeed = 5.0f;
    } else if (((self->actor.projectedPos.z > 0.0f) && (fabsf(flightTarget.x - self->actor.world.pos.x) < 50.0f) &&
                (fabsf(flightTarget.y - self->actor.world.pos.y) < 50.0f) &&
                (fabsf(flightTarget.z - self->actor.world.pos.z) < 50.0f)) ||
               (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->hopTimer = 0;
        self->unkTimer250 = self->hopTimer;
        self->unusedTimer24E = self->hopTimer;
        self->unkTimer24C = self->hopTimer;
        self->rotStep = 0.0f;
        self->targetRightWingRotX = 0.0f;
        self->targetLeftWingRotX = 0.0f;
        self->targetRotY = self->actor.yawTowardsPlayer;
        self->targetRotX = self->actor.world.rot.x - 2000.0f;
        self->actor.gravity = -0.2f;
        self->targetHeadRotZ = 0.0f;
        self->actionFunc = EnAttackNiw_AimAtPlayer;
        self->targetXZSpeed = 5.0f;
    } else {
        self->unkTimer24C = 15;
        self->targetBodyRotY = -10000.0f;
        self->targetHeadRotZ = -3000.0f;
        EnAttackNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_AND_WAVING);
    }
}
#endif
}
