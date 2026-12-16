/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_math.c.
 * MM3D's sine and cosine of a binary angle return the float themselves, so Math_SinF and Math_CosF return
 * Math_SinU and Math_CosU of the angle where mm scales sins and coss by 1 / SHRT_MAX. Rand_CenteredFloat calls
 * FUN_001e8770, the game's Rand_Centered. */
#include "global.h"

extern "C" {

f32 Math_CosF(f32 rad) {
    return Math_CosU(RAD_TO_BINANG(rad));
}

f32 Math_SinF(f32 rad) {
    return Math_SinU(RAD_TO_BINANG(rad));
}

f32 Rand_ZeroFloat(f32 scale) {
    return Rand_ZeroOne() * scale;
}

f32 Rand_CenteredFloat(f32 scale) {
    return FUN_001e8770() * scale;
}
}
