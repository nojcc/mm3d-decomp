/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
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
}
