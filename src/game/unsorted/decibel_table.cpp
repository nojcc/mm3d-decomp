/* armcc 5.04 b82 matched TU. */
/* FUN_001c2294 (0x1C2294): a table's value for a level of decibels. Written from the game's code. */
#include "global.h"

static inline f32 Clamp(f32 v, f32 hi, f32 lo) {
    if (v > hi) {
        v = hi;
    } else if (v < lo) {
        v = lo;
    }
    return v;
}

extern "C" {

f32 FUN_001c2294(f32 db) {
    s32 index = (s32)(Clamp(db, 6.0f, -90.4f) * 10.0f) + 904;

    return D_00632840[index];
}
}
