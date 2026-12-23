/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * EnDinofos_CircleAroundPlayer. `this` is `self`, and Animation_OnFrame is FUN_0022dc60 with a step of 2/3. */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

#ifndef NA_SE_EN_RIZA_WALK
#define NA_SE_EN_RIZA_WALK 0x1000496
#endif

extern "C" {

void EnDinofos_CircleAroundPlayer(EnDinofos* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 angle;
    f32 targetDistAdjustment = 0.0f;

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xBB8);
    if (!EnDinofos_Dodge(self, play)) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            if (self->actor.speed >= 0.0f) {
                angle = BINANG_ADD(self->actor.shape.rot.y, 0x4000);
            } else {
                angle = BINANG_SUB(self->actor.shape.rot.y, 0x4000);
            }

            angle = self->actor.wallYaw - angle;

            // facing wall
            if (ABS_ALT(angle) > 0x4000) {
                self->actor.speed *= -0.8f;
                if (self->actor.speed < 0.0f) {
                    self->actor.speed -= 0.5f;
                } else {
                    self->actor.speed += 0.5f;
                }
            }
        }

        angle = BINANG_SUB(player->actor.shape.rot.y, self->actor.shape.rot.y);
        if ((angle >= 0) && (angle < 0x7800)) {
            self->actor.speed += 0.125f;
        } else if ((angle < 0) && (angle > -0x7800)) {
            self->actor.speed -= 0.125f;
        }

        if (self->actor.speed > 0.0f) {
            FUN_004f7144(&self->skelAnime, 1.0f);
        } else {
            FUN_004f7144(&self->skelAnime, -1.0f);
        }

        self->actor.world.rot.y = BINANG_ADD(self->actor.shape.rot.y, 0x4000);
        if (Actor_OtherIsTargeted(play, &self->actor)) {
            targetDistAdjustment = 100.0f;
        }

        if (self->actor.xzDistToPlayer <= (70.0f + targetDistAdjustment)) {
            Math_StepToF(&self->circlingRate, -4.0f, 1.5f);
        } else if (self->actor.xzDistToPlayer > (90.0f + targetDistAdjustment)) {
            Math_StepToF(&self->circlingRate, 4.0f, 1.5f);
        } else {
            Math_StepToF(&self->circlingRate, 0.0f, 5.65f);
        }

        self->actor.world.pos.x += Math_SinS(self->actor.shape.rot.y) * self->circlingRate;
        self->actor.world.pos.z += Math_CosS(self->actor.shape.rot.y) * self->circlingRate;
        SkelAnime_Update(&self->skelAnime);
        if (self->sidestepTimer != 0) {
            self->sidestepTimer--;
        } else {
            EnDinofos_ChooseAction(self, play);
        }

        if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 5.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_WALK);
        }
    }
}
}
