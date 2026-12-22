/* armcc 5.04 b82 matched TU. */
/* FUN_001df8c8 (0x1DF8C8): wraps an angle in radians into -pi to pi. Written from the game's code. */
#include "global.h"

static inline f32 CopySign(f32 x, f32 y) {
    *(u32*)&x = (*(u32*)&x & 0x7FFFFFFF) | (*(u32*)&y & 0x80000000);
    return x;
}

extern "C" {

f32 FUN_001df8c8(f32 angle) {
    if (angle < -3.1415927f || angle > 3.1415927f) {
        f32 half = CopySign(3.1415927f, angle);

        angle -= (s32)((angle + half) * 0.15915494f) * 6.2831855f;
    }
    return angle;
}
}
