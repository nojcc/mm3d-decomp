/* armcc 5.04 b82 matched TU. */
/* FUN_00289f98 (0x289F98): sets a vector to three random numbers, each times a scale. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00289f98(Vec3f* v, f32 scale) {
    f32 x = FUN_001e8770() * scale;
    f32 y = FUN_001e8770() * scale;
    f32 z = FUN_001e8770() * scale;

    v->x = x;
    v->y = y;
    v->z = z;
}
}
