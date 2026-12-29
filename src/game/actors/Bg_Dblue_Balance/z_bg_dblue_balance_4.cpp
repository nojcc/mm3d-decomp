/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.c.
 * func_80B8296C (0x4E68F8) is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Bg_Dblue_Balance/z_bg_dblue_balance.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the ripples last half as long again. About 70 words off: when 0.5f is taken off the random number
// (0x4E6950).
static s8 D_80B83A90[] = { 0, 4 };
static s8 D_80B83A94[] = { 0, 2, 4, 6 };

void func_80B8296C(PlayState* play, Vec3f* arg1, f32 arg2) {
    s32 i;
    Vec3f sp60;
    f32 temp_f0;
    f32 temp_f20 = arg2 * 2;

    for (i = 0; i < ARRAY_COUNT(D_80B83A90); i++) {
        sp60.x = ((Rand_ZeroOne() - 0.5f) * temp_f20) + arg1->x;
        CopyF32(&sp60.y, &arg1->y);
        sp60.z = ((Rand_ZeroOne() - 0.5f) * temp_f20) + arg1->z;
        EffectSsGRipple_Spawn(play, &sp60, 500, 2000, D_80B83A90[i] * 3.0f * 0.5f + 0.5f);
    }

    for (i = 0; i < ARRAY_COUNT(D_80B83A94); i++) {
        temp_f0 = Rand_ZeroOne();
        temp_f20 = 1.0f - SQ(temp_f0);
        if ((s32)Rand_Next() > 0) {
            temp_f20 = -temp_f20;
        }

        sp60.x = (temp_f20 * arg2) + arg1->x;
        CopyF32(&sp60.y, &arg1->y);

        temp_f0 = Rand_ZeroOne();
        temp_f20 = 1.0f - SQ(temp_f0);
        if ((s32)Rand_Next() > 0) {
            temp_f20 = -temp_f20;
        }
        sp60.z = (temp_f20 * arg2) + arg1->z;

        EffectSsGRipple_Spawn(play, &sp60, 400, 800, D_80B83A94[i] * 3.0f * 0.5f + 0.5f);
    }
}
#endif
}
