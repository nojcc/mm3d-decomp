/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_effect_soft_sprite.c.
 * EffectSs_LerpU8 as mm's but for the order of the multiply's operands, which MM3D's vmla takes the other way;
 * EffectSs_LerpInv as mm's but for an (s16) on the sum, which keeps the zero case from sharing its sign extension. */
#include "global.h"

extern "C" {

u8 EffectSs_LerpU8(u8 a, u8 b, f32 weight) {
    return ((f32)b - (f32)a) * weight + a;
}

s16 EffectSs_LerpInv(s16 a, s16 b, s32 weightInv) {
    s16 ret = (weightInv == 0) ? b : (s16)(a + (s32)((b - a) / (f32)weightInv));

    return ret;
}
}
