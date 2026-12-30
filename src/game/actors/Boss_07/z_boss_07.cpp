/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_07/z_boss_07.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * Boss07_Incarnation_SpawnDust sets accel.y before accel.x and accel.z (mm sets it after them), and its dust
 * colors are file-level statics (mm's are function-local); Boss07_Wrath_SetupIdle scales a given idle timer by 3/2
 * for 30 frames a second, rounded.
 * FUN_0026f764 is mm's Boss07_Incarnation_Stunned. Animation_OnFrame is FUN_0022dc60 (its third argument 2/3), the
 * first sound is another id (0x26F7B0), and FUN_003794b0, mm's Boss07_Incarnation_SetupTaunt, also gets play
 * (0x26F818). Boss07_SmoothStop is static: MM3D inlines it.
 * FUN_0026fa2c (0x26FA2C) is mm's Boss07_Incarnation_Taunt. The first test is subAction <= 1 (0x26FA44), mm's < 2; the
 * frame test is FUN_0022dc60 at 2/3 speed (0x26FA70), FUN_00334b18 is Boss07_Incarnation_SetupRun, and the sounds
 * are its own numbers (0x26FA4C, 0x26FA80, 0x26FB04).
 * FUN_0037dff0 (0x37DFF0) is mm's Boss07_Wrath_ShockStunned. whipShockMaxIndex is counted down as mm's
 * Boss07_Wrath_ShockWhip counts down whipShockMinIndex (mm's line 2598), not with DECR, which leaves a loop here: the
 * game has the two turns unrolled (0x37E018 to 0x37E030). MM3D's: the timer is 30, mm's 20 (0x37E00C), the frame
 * limit 105, mm's 70 (0x37E038), and the animation test is FUN_0022dc60 at 2/3 speed (0x37E0A4). FUN_00538ed0 is
 * Boss07_Wrath_ChooseJump. The sounds are the ids the game loads.
 * FUN_004cfab0 updates the skeleton where mm calls SkelAnime_Update. */
#include "game/actors/Boss_07/z_boss_07.h"

extern "C" {

static Color_RGBA8 sDustPrimColor = { 60, 50, 20, 255 };
static Color_RGBA8 sDustEnvColor = { 40, 30, 30, 255 };

void Boss07_Incarnation_SpawnDust(Boss07* self, PlayState* play, u8 dustSpawnFrameMask, u8 spawnPos) {
    u8 i;

    if (!(self->frameCounter & dustSpawnFrameMask) && ((dustSpawnFrameMask == 0) || (self->actor.speed > 1.0f))) {
        for (i = 0; i < MAJORAS_INCARNATION_FOOT_MAX; i++) {
            Vec3f pos;
            Vec3f velocity;
            Vec3f accel;

            velocity.x = Rand_CenteredFloat(5.0f);
            velocity.y = Rand_ZeroFloat(2.0f) + 1.0f;
            velocity.z = Rand_CenteredFloat(5.0f);

            accel.y = -0.1f;
            accel.x = accel.z = 0.0f;

            pos.y = Rand_ZeroFloat(10.0f) + 3.0f;

            if ((u32)spawnPos != MAJORAS_INCARNATION_DUST_SPAWN_POS_FEET) {
                pos.x = self->actor.focus.pos.x + Rand_CenteredFloat(150.0f);
                pos.z = self->actor.focus.pos.z + Rand_CenteredFloat(150.0f);
            } else {
                pos.z = self->incarnationFeetPos[i].z + Rand_CenteredFloat(20.0f);
                pos.x = self->incarnationFeetPos[i].x + Rand_CenteredFloat(20.0f);
            }

            func_800B0EB0(play, &pos, &velocity, &accel, &sDustPrimColor, &sDustEnvColor,
                          Rand_ZeroFloat(150.0f) + 350.0f, 10, Rand_ZeroFloat(5.0f) + 14.0f);
        }
    }
}

void Boss07_Wrath_SetupIdle(Boss07* self, PlayState* play, s16 idleTimer) {
    self->actionFunc = Boss07_Wrath_Idle;
    Animation_MorphToLoop(&self->skelAnime, gMajorasWrathIdleAnim, -10.0f);

    if (idleTimer != 0) {
        self->timers[0] = idleTimer * 3.0f / 2.0f + 0.5f;
    } else {
        self->timers[0] = Rand_ZeroFloat(30.0f) * 3.0f / 2.0f + 0.5f;
    }

    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
}

void FUN_0026f764(Boss07* self, PlayState* play) {
    self->actor.shape.shadowAlpha = 0;
    FUN_004cfab0(&self->skelAnime);
    Boss07_SmoothStop(self, 1.0f);

    if (self->timers[1] == 1) {
        Actor_PlaySfx(&self->actor, 0x10005A7);
    }

    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        Animation_MorphToLoop(&self->skelAnime, gMajorasIncarnationFallOverLoopAnim, -5.0f);
        self->animEndFrame = 1000.0f;
    }

    if (self->animEndFrame == 1000.0f) {
        Actor_PlaySfx(&self->actor, 0x1000A04);
    }

    if (self->timers[0] == 0) {
        FUN_003794b0(self, play);
    }

    Boss07_Incarnation_SpawnDust(self, play, 1, MAJORAS_INCARNATION_DUST_SPAWN_POS_FOCUS);
}

void FUN_0026fa2c(Boss07* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->subAction <= MAJORAS_INCARNATION_TAUNT_SUB_ACTION_DANCE_2) {
        Actor_PlaySfx(&self->actor, 0x1000A15);
    } else if ((self->subAction == MAJORAS_INCARNATION_TAUNT_SUB_ACTION_JUMP) &&
               FUN_0022dc60(&self->skelAnime, 5.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, 0x1000A0E);
    }

    FUN_004cfab0(&self->skelAnime);
    Boss07_SmoothStop(self, 2.0f);
    Math_ApproachS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 5, 0x2000);

    if ((self->timers[0] == 0) || (player->unk_D57 == 4) || (self->actor.xzDistToPlayer <= 300.0f)) {
        FUN_00334b18(self, play);
        Actor_PlaySfx(&self->actor, 0x1000A13);
    }

    Boss07_Incarnation_SpawnDust(self, play, 1, MAJORAS_INCARNATION_DUST_SPAWN_POS_FEET);
}

void FUN_0037dff0(Boss07* self, PlayState* play) {
    s32 i;

    FUN_004cfab0(&self->skelAnime);
    self->whipCollisionTimer = 30;

    for (i = 0; i < 2; i++) {
        if (self->whipShockMaxIndex != 0) {
            self->whipShockMaxIndex--;
        }
    }

    if (self->frameCounter < 105) {
        Math_ApproachF(&self->shockOrbScale, 5.0f, 0.5f, 3.0f);
        Math_ApproachF(&self->shockSparkScale, 2.5f, 0.5f, 2.0f);
        Audio_PlaySfx(0x1000502);
        Math_ApproachF(&play->lightBlend, 1.0f, 1.0f, 0.3f);
    }

    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        FUN_00538ed0(self, play, true);
    }
}
}
