/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_effect_soft_sprite_old_init.c.
 * FUN_0049a2e8 (mm's func_800B14D4) in its own unit: z_effect_soft_sprite_old_init.cpp has a static.
 * The dust's life is 11 (mm's 7). func_800B13D8 and func_800B1280 are static: MM3D inlines them.
 * FUN_0049a2e8 does not match yet (NON_MATCHING). */
#include "global.h"

extern "C" {

#define DUST_DRAWFLAG0 0
#define DUST_DRAWFLAG_RAND_COLOR_OFFSET (1 << 2)
#define DUST_UPDATE_NORMAL 0

void EffectSsDust_Spawn(PlayState* play, u16 drawFlags, Vec3f* pos, Vec3f* velocity, Vec3f* accel,
                        Color_RGBA8* primColor, Color_RGBA8* envColor, s16 scale, s16 scaleStep, s16 life,
                        u8 updateMode);

Color_RGBA8 sDustBrownPrim = { 170, 130, 90, 255 };
Color_RGBA8 sDustBrownEnv = { 100, 60, 20, 255 };

#ifdef NON_MATCHING
// 37 off, one long. The position is copied with ldm/stm; the game copies each component with ldr/str. The
// velocity and accel then sit at different stack offsets, and the brown colours are not held in sl and sl-4.
static void func_800B13D8(Vec3f* srcPos, f32 randScale, Vec3f* newPos, Vec3f* velocity, Vec3f* accel) {
    s16 randAngle;
    f32 rand = Rand_ZeroOne() * randScale;

    randAngle = Rand_ZeroOne() * 0x10000;

    *newPos = *srcPos;

    newPos->x += Math_SinS(randAngle) * rand;
    newPos->z += Math_CosS(randAngle) * rand;

    velocity->y = 1.0f;
    velocity->x = Math_SinS(randAngle);
    velocity->z = Math_CosS(randAngle);

    accel->x = 0.0f;
    accel->y = 0.0f;
    accel->z = 0.0f;
}

static void func_800B1280(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale, s16 scaleStep,
                          s16 life) {
    EffectSsDust_Spawn(play, DUST_DRAWFLAG_RAND_COLOR_OFFSET | DUST_DRAWFLAG0, pos, velocity, accel, &sDustBrownPrim,
                       &sDustBrownEnv, scale, scaleStep, life, DUST_UPDATE_NORMAL);
}

void FUN_0049a2e8(PlayState* play, f32 scale, Vec3f* pos) {
    s32 i;
    Vec3f newPos;
    Vec3f velocity;
    Vec3f accel;

    for (i = 0; i < 20; i++) {
        func_800B13D8(pos, scale, &newPos, &velocity, &accel);
        func_800B1280(play, &newPos, &velocity, &accel, 100, 30, 11);
    }
}
#endif
}
