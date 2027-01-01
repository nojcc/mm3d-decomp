/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_05/z_boss_05.c.
 * FUN_002aa398 (0x2AA398) is mm's Boss05_Fragment_Move; the body is unchanged but for `this`, which is `self`, and
 * the timer's index, written as the 0 mm's TIMER_CURRENT_ACTION stands for.
 * FUN_00380c4c (0x380C4C) is mm's Boss05_WalkingHead_Charge with Boss05_WalkingHead_SetupAttack inlined. MM3D's: the
 * sounds are its own ids, the skeleton is updated through FUN_004cfab0 (0x380C64), the morph is FUN_00515538 and the
 * last frame FUN_00240c08 of the same skeleton, both by animation index 0 (0x380CEC, 0x380CF8).
 * FUN_00281edc (0x281EDC) is mm's Boss05_WalkingHead_Walk with Boss05_WalkingHead_TrySpottingPlayer,
 * Boss05_WalkingHead_IsLookingAtPlayer and Boss05_WalkingHead_SetupSpottedPlayer inlined. MM3D's: the sound is its own
 * id (0x281EE4), the skeleton is updated through FUN_004cfab0 (0x281EF8), the setup of the idle state is a call
 * (0x281FA0), the yaw difference has no local of its own (0x281FA4), the morph is FUN_00515538 by animation index 4 and
 * the timer is 1.5 times as long (0x282004).
 * FUN_00281d48 (0x281D48) is mm's Boss05_WalkingHead_Idle with Boss05_WalkingHead_SetupWalk and
 * Boss05_WalkingHead_TrySpottingPlayer inlined. MM3D's: the skeleton is updated through FUN_004cfab0 (0x281D58), the
 * walk is animation index 9 (0x281DBC) and the walk timer is 1.5 times as long, rounded (0x281DF0, 0x281DF8). */
#include "game/actors/Boss_05/z_boss_05.h"

extern "C" {

void FUN_002aa398(Boss05* self, PlayState* play) {
    Actor_MoveWithGravity(&self->dyna.actor);

    if (self->fragmentState == BIO_BABA_FRAGMENT_STATE_SPAWNED) {
        Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 20.0f, 50.0f, 40.0f,
                                UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
        if (self->dyna.actor.bgCheckFlags & BGCHECKFLAG_WATER) {
            self->fragmentState = BIO_BABA_FRAGMENT_STATE_UNDERWATER;
        } else {
            self->fragmentState = BIO_BABA_FRAGMENT_STATE_ABOVE_WATER;
        }
    }

    if (self->fragmentState == BIO_BABA_FRAGMENT_STATE_UNDERWATER) {
        Math_ApproachF(&self->dyna.actor.velocity.y, 1.0f, 1.0f, 0.1f);
        Math_ApproachZeroF(&self->dyna.actor.speed, 0.5f, 0.5f);
        self->dyna.actor.shape.rot.x += self->fragmentAngularVelocity.x;
        self->dyna.actor.shape.rot.y += self->fragmentAngularVelocity.y;

        if (self->timers[0] == 0) {
            Actor_Kill(&self->dyna.actor);
        }
    } else {
        switch (self->fragmentState) {
            case BIO_BABA_FRAGMENT_STATE_ABOVE_WATER:
                self->dyna.actor.velocity.y = Rand_ZeroFloat(3.0f) + 3.0f;
                self->dyna.actor.speed = Rand_CenteredFloat(5.0f) + 5.0f;
                self->dyna.actor.world.rot.y = Rand_ZeroFloat(0x10000);
                self->dyna.actor.gravity = -1.0f;
                self->fragmentState = BIO_BABA_FRAGMENT_STATE_FLYING_THROUGH_AIR;
                break;

            case BIO_BABA_FRAGMENT_STATE_FLYING_THROUGH_AIR:
                Actor_MoveWithGravity(&self->dyna.actor);

                if (self->fragmentPos.y < (self->dyna.actor.floorHeight - 30.0f)) {
                    Actor_Kill(&self->dyna.actor);
                }
                break;

            default:
                break;
        }
    }
}

static void Boss05_WalkingHead_SetupAttack(Boss05* self, PlayState* play) {
    self->actionFunc = FUN_002aa2b4;
    FUN_00515538(&self->skelAnime, 0, 0.0f);
    self->animEndFrame = FUN_00240c08(&self->skelAnime, 0);
    Actor_PlaySfx(&self->dyna.actor, 0x100049F);
}

void FUN_00380c4c(Boss05* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, 0x100046E);
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachF(&self->dyna.actor.speed, 8.0f, 1.0f, 4.0f);
    Math_ApproachS(&self->dyna.actor.world.rot.y, self->dyna.actor.yawTowardsPlayer, 5, self->walkAngularVelocityY);
    Math_ApproachF(&self->walkAngularVelocityY, 4000.0f, 1.0f, 400.0f);

    if ((self->timers[0] == 0) || (self->dyna.actor.xyzDistToPlayerSq <= SQ(150.0f))) {
        Boss05_WalkingHead_SetupAttack(self, play);
    }
}

static s32 Boss05_WalkingHead_IsLookingAtPlayer(Boss05* self, PlayState* play) {
    if (ABS_ALT((s16)(self->dyna.actor.yawTowardsPlayer - self->dyna.actor.shape.rot.y)) < 0x3000) {
        return true;
    } else {
        return false;
    }
}

static void Boss05_WalkingHead_SetupSpottedPlayer(Boss05* self, PlayState* play) {
    self->actionFunc = FUN_002aa2fc;
    FUN_00515538(&self->skelAnime, 4, 0.0f);
    self->timers[0] = 30;
}

static void Boss05_WalkingHead_TrySpottingPlayer(Boss05* self, PlayState* play) {
    if (Boss05_WalkingHead_IsLookingAtPlayer(self, play) && (self->dyna.actor.xyzDistToPlayerSq <= SQ(200.0f)) &&
        (fabsf(self->dyna.actor.playerHeightRel) < 70.0f)) {
        Boss05_WalkingHead_SetupSpottedPlayer(self, play);
    }
}

static void Boss05_WalkingHead_SetupWalk(Boss05* self, PlayState* play) {
    self->actionFunc = FUN_00281edc;
    Animation_MorphToLoop(&self->skelAnime, 9, 0.0f);
    self->timers[0] = TRUNCF_BINANG(Rand_ZeroFloat(80.0f) + 60.0f) * 3.0f * 0.5f + 0.5f;
    self->walkTargetPos.x = Rand_CenteredFloat(400.0f) + self->dyna.actor.world.pos.x;
    self->walkTargetPos.z = Rand_CenteredFloat(400.0f) + self->dyna.actor.world.pos.z;
    self->walkAngularVelocityY = 0.0f;
}

void FUN_00281d48(Boss05* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->dyna.actor.speed, 1.0f, 2.5f);
    Math_ApproachS(&self->dyna.actor.shape.rot.x, 0, 2, 0x400);
    Math_ApproachS(&self->dyna.actor.shape.rot.z, 0, 2, 0x400);

    if (self->timers[0] == 0) {
        Boss05_WalkingHead_SetupWalk(self, play);
    }

    Boss05_WalkingHead_TrySpottingPlayer(self, play);
}

void FUN_00281edc(Boss05* self, PlayState* play) {
    f32 diffX;
    f32 diffZ;

    Actor_PlaySfx(&self->dyna.actor, 0x100048F);
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachF(&self->dyna.actor.speed, 5.0f, 1.0f, 2.0f);
    diffX = self->walkTargetPos.x - self->dyna.actor.world.pos.x;
    diffZ = self->walkTargetPos.z - self->dyna.actor.world.pos.z;
    Math_ApproachS(&self->dyna.actor.world.rot.y, Math_Atan2S(diffX, diffZ), 5, self->walkAngularVelocityY);
    Math_ApproachF(&self->walkAngularVelocityY, 2000.0f, 1.0f, 100.0f);

    if ((self->timers[0] == 0) || ((SQ(diffX) + SQ(diffZ)) < SQ(50.0f))) {
        FUN_00380d54(self, play);
    }

    Boss05_WalkingHead_TrySpottingPlayer(self, play);
}
}
