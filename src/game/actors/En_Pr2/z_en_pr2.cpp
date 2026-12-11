/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr2/z_en_pr2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnPr2_IsOnScreen is
 * static (MM3D inlines it), the alpha fades with step 100 and minimum 30 (mm's are 30 and 100), and the timers are
 * scaled for 30 frames a second (returnHomeTimer 30, mainTimer 150, targetingTimer through FUN_001f7488). */
#include "game/actors/En_Pr2/z_en_pr2.h"

extern "C" {

static s32 EnPr2_IsOnScreen(EnPr2* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 screenPosX;
    s16 screenPosY;

    Actor_GetScreenPos(play, &self->actor, &screenPosX, &screenPosY);

    if ((fabsf(player->actor.world.pos.y - self->actor.world.pos.y) > 160.0f) ||
        (self->actor.projectedPos.z < -40.0f) || !((screenPosX >= 0) && (screenPosX <= SCREEN_WIDTH)) ||
        (screenPosY < 0) || (screenPosY > SCREEN_HEIGHT)) {
        return false;
    }

    if (!(player->stateFlags1 & PLAYER_STATE1_8000000)) {
        return false;
    } else {
        return true;
    }
}

void EnPr2_Attack(EnPr2* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    WaterBox* waterBox;

    Math_ApproachF(&self->scale, 0.02f, 0.1f, 0.005f);
    if ((self->mainTimer == 0) || !(player->stateFlags1 & PLAYER_STATE1_8000000) || (self->type == PR2_TYPE_PASSIVE)) {
        EnPr2_SetupIdle(self);
        return;
    }

    if (self->alpha != 255) {
        self->actor.speed = 0.0f;
        Math_SmoothStepToS(&self->alpha, 0, 1, 100, 30);
        if (self->alpha < 2) {
            Actor_Kill(&self->actor);
        }
    } else {
        FUN_004cfab0(&self->skelAnime);

        if ((self->targetingTimer == 0) && (fabsf(self->actor.world.rot.y - self->yawTowardsWaypoint) < 200.0f)) {
            Math_Vec3f_Copy(&self->waypointPos, &player->actor.world.pos);
        }

        if ((Rand_ZeroOne() < 0.3f) && !self->bubbleToggle) {
            self->bubbleToggle = true;
            self->randomTargetHeightOffset = Rand_ZeroFloat(30.0f);
        }

        self->waypointPos.y = player->actor.world.pos.y + 30.0f + self->randomTargetHeightOffset;
        Math_ApproachF(&self->actor.speed, 5.0f, 0.3f, 1.0f);
        self->wallCollisionAngleAdjustment = 0;

        if (self->type == PR2_TYPE_RESIDENT) {
            f32 deltaX = self->actor.world.pos.x - self->newHome.x;
            f32 deltaZ = self->actor.world.pos.z - self->newHome.z;
            f32 homeDistance = sqrtf(SQ(deltaX) + SQ(deltaZ));

            if (homeDistance > self->agroDistance) {
                self->returnHomeTimer = 30;
                EnPr2_SetupIdle(self);
                return;
            }
        } else {
            Math_Vec3f_Copy(&self->newHome, &self->actor.world.pos);
        }

        if (BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                             &self->waterSurfaceHeight, &waterBox)) {
            if ((self->waterSurfaceHeight - 40.0f) < self->waypointPos.y) {
                self->waypointPos.y = self->waterSurfaceHeight - 40.0f;
            }
        }

        if ((self->type == PR2_TYPE_SPAWNED) && !EnPr2_IsOnScreen(self, play)) {
            if (self->alpha == 255) {
                self->alpha = 254;
            }
        } else {
            if (self->collider.base.atFlags & AT_HIT) {
                self->targetingTimer = FUN_001f7488(30, 30);
                self->mainTimer = 150;
                if (self->type != PR2_TYPE_RESIDENT) {
                    EnPr2_SetupIdle(self);
                }
            }
            self->yawTowardsWaypoint = Math_Vec3f_Yaw(&self->actor.world.pos, &self->waypointPos);
            EnPr2_HandleYaw(self, self->yawTowardsWaypoint);
        }
    }
}

void EnPr2_HandleYaw(EnPr2* self, s16 targetYRot) {
    s16 yawDiff = targetYRot - self->actor.world.rot.y;

    if (yawDiff > 10000) {
        yawDiff = 10000;
    } else if (yawDiff < -10000) {
        yawDiff = -10000;
    }

    Math_ApproachF(&self->actor.world.pos.y, self->waypointPos.y, 0.3f, 5.0f);

    if (fabsf(self->actor.world.pos.y - self->waypointPos.y) > 10.0f) {
        Math_SmoothStepToS(&self->actor.world.rot.x,
                           Math_Vec3f_Pitch(&self->actor.world.pos, &self->waypointPos) * 0.3f, 20, 0x1388, 0x1F4);
    } else {
        Math_SmoothStepToS(&self->actor.world.rot.x, 0, 20, 0x1388, 0x1F4);
    }

    if (fabsf(self->actor.world.rot.y - targetYRot) < 30.0f) {
        Math_ApproachZeroF(&self->slowLimbYaw, 0.5f, 20.0f);
    } else {
        Math_ApproachF(&self->slowLimbYaw, yawDiff, 0.5f, 3000.0f);
    }

    Math_SmoothStepToS(&self->actor.world.rot.y, targetYRot, 1, 0x7D0, 300);
}
}
