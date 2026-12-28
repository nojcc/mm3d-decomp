/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baguo/z_en_baguo.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's EnBaguo_Idle: the
 * roll lasts 57 frames (mm 38) and sets targetRotation.z before zRollDirection (mm: after); EnBaguo_Roll idles for
 * 150 frames (mm 100), sets the speed before the action function there and in EnBaguo_SetupRetreatUnderground (mm:
 * after), and on a bounce flips its roll every time, at -7 then -4 scaled by 2/3 (mm: once, at -7).
 * EnBaguo_RetreatUnderground turns by 3600 a frame (mm 0x1518, scaled by 2/3). EnBaguo_SetupRetreatUnderground is
 * static: MM3D inlines it.
 * EnBaguo_PostLimbDraw (0x50D058), which EnBaguo_DrawBody passes to SkelAnime_DrawOpa (0x3F5758), takes MM3D's limb
 * matrix and passes it to Collider_UpdateSpheres. */
#include "game/actors/En_Baguo/z_en_baguo.h"

extern "C" {

void EnBaguo_UndergroundIdle(EnBaguo* self, PlayState* play) {
    self->action = NEJIRON_ACTION_INACTIVE;
    if ((self->actor.xzDistToPlayer < 200.0f) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
        self->actor.draw = EnBaguo_DrawBody;
        Actor_PlaySfx(&self->actor, NA_SE_EN_BAKUO_APPEAR);
        self->actor.world.rot.z = 0;
        self->actor.world.rot.x = self->actor.world.rot.z;
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actionFunc = EnBaguo_EmergeFromUnderground;
    }
    self->actor.shape.rot.y = self->actor.world.rot.y;
}

// MM3D's turn of 0xE10 a frame and timer of 90 are mm's 0x1518 and 60 scaled for 30 frames a second.
void EnBaguo_EmergeFromUnderground(EnBaguo* self, PlayState* play) {
    self->actor.world.rot.y += 0xE10;
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if ((play->gameplayFrames % 8) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale - 20.0f, 10,
                                 8.0f, 500, 10, true);
    }
    Math_ApproachF(&self->actor.shape.shadowScale, 50.0f, 0.3f, 5.0f);
    Math_ApproachF(&self->actor.shape.yOffset, 2700.0f, 100.0f, 500.0f);
    if (self->actor.shape.yOffset > 2650.0f) {
        self->action = NEJIRON_ACTION_ACTIVE;
        self->actor.shape.yOffset = 2700.0f;
        self->timer = 90;
        self->actionFunc = EnBaguo_Idle;
    }
}

// MM3D's frame count: past 38 where mm has 26 and up.
void EnBaguo_Idle(EnBaguo* self, PlayState* play) {
    s16 absoluteYaw;
    s16 yaw;

    if (self->timer != 0) {
        // Depending on how the last roll ended, self actor may be "sitting" on
        // something other than its legs. This slowly corrects that.
        Math_SmoothStepToS(&self->actor.world.rot.x, 0, 10, 0x64, 0x3E8);
        Math_SmoothStepToS(&self->actor.world.rot.z, 0, 10, 0x64, 0x3E8);

        // If self actor isn't mostly facing the player, do a discrete turn towards
        // them. It takes 8 frames to turn, and we must wait 8 frames to do another.
        if ((self->timer & 8) != 0) {
            if (fabsf(self->actor.world.rot.y - self->actor.yawTowardsPlayer) > 200.0f) {
                Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 30, 0x12C, 0x3E8);
                if ((play->gameplayFrames % 8) == 0) {
                    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos,
                                             self->actor.shape.shadowScale - 20.0f, 10, 8.0f, 500, 10, true);
                    Actor_PlaySfx(&self->actor, NA_SE_EN_BAKUO_VOICE);
                }
            }
        }
        self->actor.shape.rot.y = self->actor.world.rot.y;
    } else {
        yaw = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
        absoluteYaw = ABS_ALT(yaw);
        Math_Vec3f_Copy(&self->targetRotation, &gZeroVec3f);
        Math_Vec3f_Copy(&self->currentRotation, &gZeroVec3f);

        if (absoluteYaw < 0x2000) {
            self->targetRotation.x = 2000.0f;
        } else {
            self->targetRotation.z = 2000.0f;
            self->zRollDirection = NEJIRON_DIRECTION_RIGHT;
            if ((s16)(self->actor.yawTowardsPlayer - self->actor.world.rot.y) > 0) {
                self->zRollDirection = NEJIRON_DIRECTION_LEFT;
            }
        }

        self->timer = 57;
        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        self->bouncedFlag = 0;
        self->actionFunc = EnBaguo_Roll;
    }
}

static void EnBaguo_SetupRetreatUnderground(EnBaguo* self) {
    self->actor.speed = 0.0f;
    self->action = NEJIRON_ACTION_RETREATING;
    self->actionFunc = EnBaguo_RetreatUnderground;
}

void EnBaguo_Roll(EnBaguo* self, PlayState* play) {
    f32 xDistanceFromHome = self->actor.home.pos.x - self->actor.world.pos.x;
    f32 zDistanceFromHome = self->actor.home.pos.z - self->actor.world.pos.z;

    if ((sqrtf(SQ(xDistanceFromHome) + SQ(zDistanceFromHome)) > self->maxDistanceFromHome) ||
        (Player_GetMask(play) == PLAYER_MASK_STONE)) {
        EnBaguo_SetupRetreatUnderground(self);
    } else if (self->timer == 0) {
        self->timer = 150;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->actor.speed = 0.0f;
        self->actionFunc = EnBaguo_Idle;
    } else {
        if (self->collider.base.atFlags & AT_BOUNCED) {
            if (!self->bouncedFlag) {
                self->zRollDirection ^= 1;
                self->bouncedFlag = 1;
                self->actor.speed = -7.0f * 2.0f / 3.0f;
            } else {
                self->zRollDirection ^= 1;
                self->actor.speed = -4.0f * 2.0f / 3.0f;
            }
        }

        Math_ApproachF(&self->currentRotation.x, self->targetRotation.x, 0.2f, 1000.0f);
        Math_ApproachF(&self->currentRotation.z, self->targetRotation.z, 0.2f, 1000.0f);
        Math_ApproachF(&self->actor.speed, 5.0f, 0.3f, 0.5f);
        self->actor.world.rot.x += TRUNCF_BINANG(self->currentRotation.x);

        if (self->currentRotation.z != 0.0f) {
            if (self->zRollDirection == NEJIRON_DIRECTION_RIGHT) {
                self->actor.world.rot.z += TRUNCF_BINANG(self->currentRotation.z);
            } else {
                self->actor.world.rot.z -= TRUNCF_BINANG(self->currentRotation.z);
            }
        }

        Actor_PlaySfx(&self->actor, NA_SE_EN_BAKUO_ROLL);
    }
}

void EnBaguo_RetreatUnderground(EnBaguo* self, PlayState* play) {
    self->actor.world.rot.y -= 3600;
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if ((play->gameplayFrames % 8) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale - 20.0f, 10,
                                 8.0f, 500, 10, true);
    }

    Math_ApproachF(&self->actor.shape.yOffset, -3000.0f, 100.0f, 500.0f);
    Math_ApproachZeroF(&self->actor.shape.shadowScale, 0.3f, 5.0f);

    if (self->actor.shape.yOffset < -2970.0f) {
        self->actor.shape.yOffset = -3000.0f;
        self->actor.draw = EnBaguo_DrawBody;
        Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
        Actor_PlaySfx(&self->actor, NA_SE_EN_BAKUO_APPEAR);
        self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->actionFunc = EnBaguo_UndergroundIdle;
    }
}

void EnBaguo_PostDetonation(EnBaguo* self, PlayState* play) {
    if (self->timer == 0) {
        Actor_Kill(&self->actor);
    }
    if (self->timer > 38) {
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    }
}

void EnBaguo_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBaguo* self = (EnBaguo*)thisx;

    Collider_UpdateSpheres(limbIndex, &self->collider, mtx);
}
}
