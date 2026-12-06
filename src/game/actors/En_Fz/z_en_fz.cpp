/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fz/z_en_fz.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the third argument MM3D's
 * CollisionCheck_SpawnShieldParticles takes. */
#include "game/actors/En_Fz/z_en_fz.h"

extern "C" {

void EnFz_Damaged(EnFz* self, PlayState* play, Vec3f* hitPos, s32 numEffects, f32 randPosRange) {
    s32 i;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;
    Color_RGBA8 primColor;
    Color_RGBA8 envColor;
    f32 scale;
    s32 life;

    accel.x = accel.z = 0.0f;
    accel.y = -1.0f;
    primColor.r = 155;
    primColor.g = 255;
    primColor.b = 255;
    primColor.a = 255;
    envColor.r = 200;
    envColor.g = 200;
    envColor.b = 200;

    for (i = 0; i < numEffects; i++) {
        scale = 0.6f + Rand_CenteredFloat(0.3f);
        life = 12 + (s32)Rand_CenteredFloat(5.0f);
        pos.x = hitPos->x + Rand_CenteredFloat(randPosRange);
        pos.y = hitPos->y + Rand_ZeroFloat(randPosRange);
        pos.z = hitPos->z + Rand_CenteredFloat(randPosRange);
        velocity.x = Rand_CenteredFloat(10.0f);
        velocity.y = Rand_ZeroFloat(10.0f) + 2.0f;
        velocity.z = Rand_CenteredFloat(10.0f);
        EffectSsEnIce_Spawn(play, &pos, scale, &velocity, &accel, &primColor, &envColor, life);
    }

    CollisionCheck_SpawnShieldParticles(play, hitPos, 8);
}
}
