/* armcc 5.04 b82 matched TU. */
/* FUN_0016681c (0x16681C): returns 0 below 0.5f and 1 from there. FUN_0016689c (0x16689C): returns the sine of an
 * angle in turns. Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_0016681c(f32 value) {
    return (value < 0.5f) ? 0.0f : 1.0f;
}

f32 FUN_0016689c(f32 turns) {
    return Math_SinU((u32)(turns * 65536.0f));
}
}
