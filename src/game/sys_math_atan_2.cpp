/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_math_atan.c. Math_Atan2S_XY, unchanged, in its own
 * unit so that it calls Math_Atan2S (sys_math_atan.cpp) out of line; the game's tail branch to it is a NOP, as
 * Math_Atan2S follows it. */
#include "global.h"

extern "C" {

s16 Math_Atan2S_XY(f32 x, f32 y) {
    return Math_Atan2S(y, x);
}
}
