/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bb/z_en_bb.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnBb_Down bounces
 * back up at 0.8 of its fall speed (mm: 0.7), updates the skeleton with FUN_004cfab0 and checks frame 5 with
 * FUN_004cfac0. EnBb_CheckForWall is static and inlined.
 * EnBb_Dead: its fragments fall by gravity * 2/3 a frame (30 fps), func_800B3030 takes MM3D's extra argument 11,
 * Math_Vec3f_Sum is FUN_001ee1dc, and the inlined EnBb_SetupWaitForRevive (static) waits 300 frames (mm 200) and
 * clears shape.rot.x after raising world.pos.y (mm before).
 * EnBb_SetupDead sets the timer to 23 (mm 15) and sets speed before the timer and gravity before velocity.y (mm the
 * other way round), as the game's stores are ordered; its func_800BE568 is FUN_0048aee8.
 */
#include "game/actors/En_Bb/z_en_bb.h"

extern "C" {

static void EnBb_CheckForWall(EnBb* self) {
    s16 yawDiff;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        yawDiff = self->actor.shape.rot.y - self->actor.wallYaw;
        if (ABS_ALT(yawDiff) > 0x4000) {
            self->actor.shape.rot.y = ((self->actor.wallYaw * 2) - self->actor.shape.rot.y) - 0x8000;
        }

        self->targetYRotation = self->actor.shape.rot.y;
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WALL;
    }
}

void EnBb_Down(EnBb* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    EnBb_CheckForWall(self);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
        if (self->timer == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_UP);
            EnBb_SetupFlyIdle(self);
            return;
        }

        if (self->actor.velocity.y < -14.0f) {
            self->actor.velocity.y *= -0.8f;
        } else {
            self->actor.velocity.y = 10.0f;
        }

        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, 7.0f, 2, 2.0f, 0, 0, false);
        Math_ScaledStepToS(&self->actor.shape.rot.y, BINANG_ADD(self->actor.yawTowardsPlayer, 0x8000), 0xBB8);
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_WING);
    }

    if (self->timer > 0) {
        self->timer--;
    }
}

void EnBb_Revive(EnBb* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->actor.shape.rot.y += 0x1F00;

    if (Math_StepToF(&self->actor.scale.x, 0.01f, 0.0005f)) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->collider.base.acFlags |= AC_ON;
        self->collider.base.atFlags |= AT_ON;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        EnBb_SetupFlyIdle(self);
    }

    self->actor.scale.z = self->actor.scale.x;
    self->actor.scale.y = ((0.01f - self->actor.scale.x) * 0.5f) + 0.01f;
}

static void EnBb_SetupWaitForRevive(EnBb* self) {
    self->actor.draw = NULL;
    self->bodyPartDrawStatus = BB_BODY_PART_DRAW_STATUS_ALIVE;
    self->drawDmgEffAlpha = 0.0f;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actor.world.pos.y += 50.0f;
    self->actor.shape.rot.x = 0;
    self->timer = 300;
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->actor.gravity = 0.0f;
    self->actionFunc = EnBb_WaitForRevive;
}

void EnBb_Dead(EnBb* self, PlayState* play) {
    s32 i;

    self->timer--;
    Math_SmoothStepToS(&self->actor.world.rot.z, 0x4000, 4, 0x1000, 0x400);

    if (self->timer == 0) {
        for (i = 0; i < BUBBLE_BODYPART_MAX; i++) {
            func_800B3030(play, &self->bodyPartsPos[i], &gZeroVec3f, &gZeroVec3f, 40, 7, 2, 11);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->bodyPartsPos[i], 11, NA_SE_EN_EXTINCT);
        }

        EnBb_SetupWaitForRevive(self);
    } else {
        for (i = 0; i < BUBBLE_BODYPART_MAX; i++) {
            FUN_001ee1dc(&self->bodyPartsPos[i], &self->bodyPartsVelocity[i], &self->bodyPartsPos[i]);
            self->bodyPartsVelocity[i].y += self->actor.gravity * (2.0f / 3.0f);
        }
    }
}

void EnBb_SetupDead(EnBb* self, PlayState* play) {
    Vec3f* bodyPartVelocity;
    Vec3f posDiff;
    f32 magnitude;
    s32 i;

    FUN_0048aee8(&self->actor, &self->collider);
    self->actor.speed = 0.0f;
    self->timer = 23;
    self->actor.shape.rot.x += 0x4E20;
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_BUBLE_DEAD);
    Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x70);
    self->actor.gravity = -1.5f;
    self->actor.velocity.y = 0.0f;
    self->actor.speed = 0.0f;
    self->bodyPartDrawStatus = BB_BODY_PART_DRAW_STATUS_DEAD;

    bodyPartVelocity = &self->bodyPartsVelocity[0];
    for (i = 0; i < BUBBLE_BODYPART_MAX; i++, bodyPartVelocity++) {
        Math_Vec3f_Diff(&self->bodyPartsPos[i], &self->actor.world.pos, &posDiff);
        magnitude = Math3D_Vec3fMagnitude(&posDiff);
        if (magnitude > 1.0f) {
            magnitude = 2.5f / magnitude;
        }

        bodyPartVelocity->x = posDiff.x * magnitude;
        bodyPartVelocity->z = posDiff.z * magnitude;
        bodyPartVelocity->y = Rand_ZeroFloat(3.5f) + 10.0f;
    }

    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnBb_Dead;
}

} // extern "C"
