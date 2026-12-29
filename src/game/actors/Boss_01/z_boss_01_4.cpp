/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * Boss01_Run. `this` is `self`. The skeleton update is FUN_004cfab0 and the on-frame tests are FUN_004cfac0;
 * the yaw step and those tests share the 2/3 scale. MM3D drops the velocity.y = 10 store and the
 * swordAndShieldCollisionEnabled store. The target step is FUN_00226120 plus an inlined Matrix_MultVecZ.
 * 0x1000999 is played where mm has NA_SE_EN_MIBOSS_GND1_OLD; the ids do not correspond, so it keeps its number. */
#include "game/actors/Boss_01/z_boss_01.h"

#define ODOLWA_WAIT_RANDOM 100

extern "C" {

// mm's Matrix_MultVecZ, on a matrix of the caller's.
void Boss01_Run(Boss01* self, PlayState* play) {
    MtxF mtx;
    Vec3f targetPos;
    f32 diffX;
    f32 diffZ;

    self->lookAtPlayer = true;
    FUN_004cfab0(&self->skelAnime);

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 16.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, 0x1000999);
    }

    self->runTargetPosRotY += self->runTargetPosAngularVelocityY * (2.0f / 3.0f);
    FUN_00226120(&mtx, MTXMODE_NEW, self->runTargetPosRotY);
    Mtx_MultVecZ(&mtx, 450.0f, &targetPos);
    diffX = targetPos.x - self->actor.world.pos.x;
    diffZ = targetPos.z - self->actor.world.pos.z;
    Math_ApproachS(&self->actor.world.rot.y, Math_Atan2S_XY(diffZ, diffX), 0xA, 0x1000);
    Math_ApproachF(&self->actor.speed, 12.0f, 1.0f, 3.0f);

    if (self->timers[0] == 0) {
        Boss01_SetupWait(self, play, ODOLWA_WAIT_RANDOM);
    }

    Boss01_SpawnDustAtFeet(self, play, 3);
    self->swordState = ODOLWA_SWORD_STATE_ACTIVE;
}
}
