/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_07/z_boss_07.c.
 * FUN_0054bae0 is mm's Boss07_Incarnation_SquattingDance. `this` is `self`. MM3D's: the voice changes every third time
 * (0x54BB10 to 0x54BB28; mm's second), the frame is tested by FUN_0022dc60 at 2/3 speed (0x54BB00), timers[1] is 30
 * (0x54BBF4; mm's 20), and the sounds are its own numbers.
 * FUN_004cfab0 updates the skeleton where mm calls SkelAnime_Update.
 * FUN_0054b9a4 (0x54B9A4) is mm's Boss07_Incarnation_Pirouette. MM3D's: timers[1] is 30 (0x54BA50; mm's 20) and the
 * sounds are its own numbers (0x54B9AC, 0x54BAA8).
 * FUN_0054bcac (0x54BCAC) is mm's Boss07_Incarnation_Moonwalk. MM3D's: timers[1] is 30 (0x54BD5C; mm's 20) and the
 * sound is its own number (0x54BCB4). */
#include "game/actors/Boss_07/z_boss_07.h"

extern "C" {

void FUN_0054b9a4(Boss07* self, PlayState* play) {
    Actor_PlaySfx(&self->actor, 0x1000A03);
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachF(&self->actor.speed, 10.0f + KREG(69), 1.0f, 1.0f);

    if (self->timers[1] == 0) {
        if (((self->frameCounter % 64) == 0) && (Rand_ZeroOne() < 0.5f)) {
            if (Rand_ZeroOne() < 0.75f) {
                self->topPrecessionVelocity = Rand_CenteredFloat(0x10000);
            } else {
                self->topPrecessionVelocity = self->actor.yawTowardsPlayer;
            }
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            self->timers[1] = 30;
            self->topPrecessionVelocity = self->actor.yawTowardsPlayer;
        }
    }

    Math_ApproachS(&self->actor.world.rot.y, self->topPrecessionVelocity, 0xA, 0x1000);

    if ((self->timers[0] == 0) || (self->actor.xzDistToPlayer <= 200.0f)) {
        FUN_00334b18(self, play);

        if (self->timers[0] != 0) {
            Actor_PlaySfx(&self->actor, 0x1000A13);
        }
    }

    self->actor.shape.rot.y += 0x2000;
}

void FUN_0054bae0(Boss07* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (FUN_0022dc60(&self->skelAnime, 5.0f, 2.0f / 3.0f)) {
        if ((self->cutsceneTimer % 3) == 0) {
            Actor_PlaySfx(&self->actor, 0x1000A0F);
        } else {
            Actor_PlaySfx(&self->actor, 0x1000A0B);
        }

        Audio_PlaySfx_AtPos(&D_00774F0C, 0x1000A0E);
        self->cutsceneTimer++;
    }

    Math_ApproachF(&self->actor.speed, KREG(67) + 10.0f, 1.0f, 3.0f);

    if (self->timers[1] == 0) {
        if ((self->frameCounter == 0) && (Rand_ZeroOne() < 0.7f)) {
            if (Rand_ZeroOne() < 0.75f) {
                self->topPrecessionVelocity = Rand_CenteredFloat(0x10000);
            } else {
                self->topPrecessionVelocity = self->actor.yawTowardsPlayer;
            }
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            self->timers[1] = 30;
            self->topPrecessionVelocity = self->actor.yawTowardsPlayer;
        }
    }

    Math_ApproachS(&self->actor.world.rot.y, self->topPrecessionVelocity, 0xA, 0x1800);

    if ((self->timers[0] == 0) || (self->actor.xzDistToPlayer <= 200.0f)) {
        FUN_00334b18(self, play);

        if (self->timers[0] != 0) {
            Actor_PlaySfx(&self->actor, 0x1000A13);
        }
    }

    Boss07_Incarnation_SpawnDust(self, play, 7, MAJORAS_INCARNATION_DUST_SPAWN_POS_FEET);
}

void FUN_0054bcac(Boss07* self, PlayState* play) {
    Actor_PlaySfx(&self->actor, 0x1000A10);
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachF(&self->actor.speed, -10.0f + KREG(69), 1.0f, 3.0f);

    if (self->timers[1] == 0) {
        if ((self->frameCounter == 0) && (Rand_ZeroOne() < 0.5f)) {
            if (Rand_ZeroOne() < 0.75f) {
                self->topPrecessionVelocity = Rand_CenteredFloat(0x10000);
            } else {
                self->topPrecessionVelocity = self->actor.yawTowardsPlayer + 0x8000;
            }
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            self->timers[1] = 30;
            self->topPrecessionVelocity = self->actor.yawTowardsPlayer + 0x8000;
        }
    }

    Math_ApproachS(&self->actor.world.rot.y, self->topPrecessionVelocity, 0xA, 0x1000);

    if (self->timers[0] == 0) {
        FUN_00334b18(self, play);
    }

    Boss07_Incarnation_SpawnDust(self, play, 7, MAJORAS_INCARNATION_DUST_SPAWN_POS_FEET);
}
}
