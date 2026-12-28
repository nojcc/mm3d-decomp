/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_07/z_boss_07.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * Boss07_Incarnation_SpawnDust sets accel.y before accel.x and accel.z (mm sets it after them), and its dust
 * colors are file-level statics (mm's are function-local); Boss07_Wrath_SetupIdle scales a given idle timer by 3/2
 * for 30 frames a second, rounded.
 * FUN_0026f764 is mm's Boss07_Incarnation_Stunned. Animation_OnFrame is FUN_0022dc60 (its third argument 2/3), the
 * first sound is another id (0x26F7B0), and FUN_003794b0, mm's Boss07_Incarnation_SetupTaunt, also gets play
 * (0x26F818). Boss07_SmoothStop is static: MM3D inlines it. */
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

static void Boss07_SmoothStop(Boss07* self, f32 maxStep) {
    Math_ApproachZeroF(&self->actor.speed, 1.0f, maxStep);

    if (self->actor.bgCheckFlags & (BGCHECKFLAG_WALL | BGCHECKFLAG_CEILING)) {
        self->actor.speed = 0.0f;
    }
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
}
