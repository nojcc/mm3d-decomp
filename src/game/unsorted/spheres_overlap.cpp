/* armcc 5.04 b82 matched TU. */
/* FUN_0023690c (0x23690C): whether two spheres overlap. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_0023690c(const Spheref* a, const Spheref* b) {
    f32 x = a->center.x - b->center.x;
    f32 y = a->center.y - b->center.y;
    f32 z = a->center.z - b->center.z;

    return a->radius + b->radius - sqrtf(x * x + y * y + z * z) > 0.0001f;
}
}
