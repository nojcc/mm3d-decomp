/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * Boss01_SpawnEffectFallingBlock (NON_MATCHING) gives a fragment the base scale 8.0f * 0.001f (mm: 3.2f * 0.001f),
 * the whole block's; MM3D's OdolwaEffect has its fields from timer on 2 bytes later.
 * FUN_00280148 is mm's Boss01_Afterimage_WaitToDespawn, as mm's but for `this`.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Boss_01/z_boss_01.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off, only the colors: the game reaches sDustPrimColor as sDustEnvColor - 4, both statics of this file's
// .data, which can be placed only once all of z_boss_01's data comes from C. The literal pool and the rest match.
void Boss01_SpawnDustAtFeet(Boss01* self, PlayState* play, u8 dustSpawnFrameMask) {
    u8 i;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;

    if (((self->frameCounter & dustSpawnFrameMask) == 0) &&
        ((self->additionalVelocityX > 1.0f) || (self->additionalVelocityZ > 1.0f) || (dustSpawnFrameMask == 0) ||
         (self->actor.speed > 1.0f))) {
        for (i = 0; i < ARRAY_COUNT(self->feetPos); i++) {
            velocity.x = Rand_CenteredFloat(5.0f);
            velocity.y = Rand_ZeroFloat(2.0f) + 1.0f;
            velocity.z = Rand_CenteredFloat(5.0f);
            accel.y = -0.1f;
            accel.x = accel.z = 0.0f;
            pos.x = self->feetPos[i].x + Rand_CenteredFloat(20.0f);
            pos.y = Rand_ZeroFloat(10.0f) + 3.0f;
            pos.z = self->feetPos[i].z + Rand_CenteredFloat(20.0f);
            func_800B0EB0(play, &pos, &velocity, &accel, &sBoss01DustPrimColor, &sBoss01DustEnvColor,
                          Rand_ZeroFloat(150.0f) + 350.0f, 10, Rand_ZeroFloat(5.0f) + 14.0f);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 32 words off, registers only: the game copies pos through r0 where armcc uses r2 and r1, and holds 0x10000 in s16
// and the scale's 8.0f * 0.001f in s17 where armcc swaps them.
void Boss01_SpawnEffectFallingBlock(OdolwaEffect* effect, Vec3f* pos, s16 isFragment) {
    s16 i;

    for (i = 1; i < ODOLWA_EFFECT_COUNT; i++, effect++) {
        if (effect->type == ODOLWA_EFFECT_NONE) {
            effect->type = ODOLWA_EFFECT_FALLING_BLOCK;
            CopyF32(&effect->pos.x, &pos->x);
            CopyF32(&effect->pos.y, &pos->y);
            CopyF32(&effect->pos.z, &pos->z);
            effect->timer = 0;
            effect->rotX = Rand_ZeroFloat(0x10000);
            effect->rotY = Rand_ZeroFloat(0x10000);
            effect->isFallingBlockFragment = isFragment;
            effect->gravity = -1.0f;

            if (!isFragment) {
                effect->angularVelocityY = Rand_CenteredFloat(0x320);
                effect->angularVelocityX = Rand_CenteredFloat(0x320);
                effect->scale = 8.0f * 0.001f;
                CopyF32(&effect->velocity.x, &gZeroVec3f.x);
                CopyF32(&effect->velocity.y, &gZeroVec3f.y);
                CopyF32(&effect->velocity.z, &gZeroVec3f.z);
            } else {
                effect->angularVelocityY = Rand_CenteredFloat(0x1F40);
                effect->angularVelocityX = Rand_CenteredFloat(0x1F40);
                effect->scale = Rand_CenteredFloat(1.6f * 0.001f) + (8.0f * 0.001f);
                effect->velocity.x = Rand_CenteredFloat(13.0f);
                effect->velocity.y = Rand_ZeroFloat(4.0f) + 7.0f;
                effect->velocity.z = Rand_CenteredFloat(13.0f);
            }

            break;
        }
    }
}
#endif

void FUN_00280148(Boss01* self, PlayState* play) {
    if (self->timers[TIMER_AFTERIMAGE_DESPAWN] == 0) {
        Actor_Kill(&self->actor);
    }
}
}
