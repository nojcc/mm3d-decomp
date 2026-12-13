/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_effect_soft_sprite_old_init.c.
 * EffectSsSibuki_SpawnBurst. Its own unit so the statics in the earlier effect files stay as they are.
 * EffectSsSibuki_Spawn is inlined: the burst builds the init struct and calls EffectSs_Spawn. */
#include "global.h"

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 moveDelay;
    /* 0x26 */ s16 direction;
    /* 0x28 */ s16 scale;
} EffectSsSibukiInitParams;

extern "C" {

#ifdef NON_MATCHING
// 16 off, same length. KREG(19) is its own pool offset 0x9FA where the game adds 0x900 then loads
// at 0xFA, and 0.0f sits after 1.99f in the pool.
static void EffectSsSibuki_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 moveDelay,
                                 s16 direction, s16 scale) {
    EffectSsSibukiInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.moveDelay = moveDelay;
    initParams.direction = direction;
    initParams.scale = scale;

    EffectSs_Spawn(play, EFFECT_SS_SIBUKI, 128, &initParams);
}

void EffectSsSibuki_SpawnBurst(PlayState* play, Vec3f* pos) {
    s16 i;
    Vec3f zeroVec = { 0.0f, 0.0f, 0.0f };
    s16 randDirection = Rand_ZeroOne() * 1.99f;

    for (i = 0; i < KREG(19) + 30; i++) {
        EffectSsSibuki_Spawn(play, pos, &zeroVec, &zeroVec, i / (KREG(27) + 6), randDirection, KREG(18) + 40);
    }
}
#endif
}
