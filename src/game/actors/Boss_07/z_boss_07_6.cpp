/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_07/z_boss_07.c.
 * Boss07_Mask_SetupIdle, Boss07_Mask_SetupDamaged and Boss07_Mask_Stunned (FUN_00302fac). `this` is `self`. MM3D's
 * differences:
 * - the idle timer is 1.5 times a random 40 to 100 (0x3E8734 to 0x3E8758), mm's a random 60 to 210, and the timers of
 *   the damage are 60 and 45 for mm's 40 and 30;
 * - while the player has PLAYER_STATE3_200, damage throws the mask at 20 away from the view's eye, up to 2500
 *   to either side, and leaves angularVelocity as it is (0x46CC18 to 0x46CC9C), and a hit without
 *   damage sets the direction too, from the player's position to the vector at Actor+0xF0 (0x46CCE4 to 0x46CD0C);
 * - damage without that flag gives the speed 30 only when hitActor is set (0x46CCA4).
 * FUN_00302fac (0x302FAC) is mm's Boss07_Mask_Stunned, with Boss07_SmoothStop and Boss07_Mask_SetupIdle inlined.
 * MM3D's: the skeleton is updated by FUN_004cfab0, the step is sREG(33) + 0.5 (0x302FCC to 0x302FF0), the eye dulls
 * past 45 frames, mm's 30 (0x3030F0), and timers[2] is 150, mm's 100 (0x30313C). The sounds have SFX_FLAG
 * folded in. */
#include "game/actors/Boss_07/z_boss_07.h"

extern "C" {

void Boss07_Mask_SetupIdle(Boss07* self, PlayState* play) {
    self->actionFunc = FUN_002c5c54;
    Animation_MorphToLoop(&self->skelAnime, gMajorasMaskFloatingAnim, -20.0f);
    self->timers[2] = (Rand_ZeroFloat(60.0f) + 40.0f) * 3.0f * 0.5f;
    self->tentacleLengthScale = 1.0f;
}

void Boss07_Mask_SetupDamaged(Boss07* self, PlayState* play, u8 damage, Actor* hitActor) {
    Player* player = GET_PLAYER(play);

    self->actionFunc = FUN_0037e0f8;
    self->timers[0] = 60;

    if ((u32)damage != 0) {
        if (player->stateFlags3 & PLAYER_STATE3_200) {
            f32 dx;
            f32 dz;
            f32 yaw;

            self->actor.speed = 20.0f;
            self->actor.velocity.y = 20.0f;
            dx = play->view.eye.x - play->view.at.x;
            dz = play->view.eye.z - play->view.at.z;
            yaw = FUN_001ee31c(-dx, -dz) * 256.0f;
            yaw += FUN_001e8770() * 5000.0f;
            while (yaw > 32767.0f) {
                yaw -= 65536.0f;
            }
            while (yaw < -32768.0f) {
                yaw += 65536.0f;
            }
            self->actor.world.rot.y = yaw;
        } else {
            self->actor.speed = (hitActor != NULL) ? 30.0f : 0.0f;
            self->actor.world.rot.y = self->actor.yawTowardsPlayer + 0x8000;
            self->angularVelocity = 0x1500;
        }
    } else {
        if (player->stateFlags3 & PLAYER_STATE3_200) {
            f32 dx;
            f32 dz;

            self->actor.speed = 20.0f;
            self->actor.velocity.y = 20.0f;
            dx = self->actor.projectedPos.x - player->actor.world.pos.x;
            dz = self->actor.projectedPos.z - player->actor.world.pos.z;
            self->actor.world.rot.y = FUN_001ee31c(dx, dz) * 256.0f;
        } else {
            self->actor.speed = 13.0f;
            self->actor.velocity.y = 10.0f;

            if (hitActor != NULL) {
                self->actor.world.rot.y = hitActor->world.rot.y;
            }
        }

        self->angularVelocity = 0x1000;
    }

    self->actor.colChkInfo.health -= damage;

    if ((s8)self->actor.colChkInfo.health <= 0) {
        self->timers[0] = 45;
    }

    self->timers[1] = 45;
}

void FUN_00302fac(Boss07* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Audio_PlaySfx_AtPos(&D_00774F0C, NA_SE_EN_COMMON_WEAKENED);
    Boss07_SmoothStop(self, sREG(33) + 0.5f);
    Math_ApproachS(&self->actor.shape.rot.x, -0x1000 + 0x4B0 * Math_SinS(self->frameCounter * 0xBB8), 5, 0x800);
    Math_ApproachS(&self->actor.shape.rot.z, -0x1000 + 0x3E8 * Math_SinS(self->frameCounter * 0x9C4), 5, 0x800);

    if (self->actor.world.pos.y > 51.0f) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_LAST1_FALL_OLD);
    }

    Math_ApproachF(&self->actor.world.pos.y, 50.0f + 10.0f * Math_SinS(self->frameCounter * 0x5DC), 0.1f,
                   self->speedToTarget);
    Math_ApproachF(&self->speedToTarget, 15.0f, 1.0f, 1.0f);

    if ((self->timers[0] > 45) || ((self->timers[0] & 2) != 0)) {
        self->maskEyeTexIndex = MAJORAS_MASK_EYE_DULL;
    }

    if (self->timers[0] == 0) {
        Boss07_Mask_SetupIdle(self, play);
        self->timers[2] = 150;
    }
}
}
