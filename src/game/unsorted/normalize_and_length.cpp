/* armcc 5.04 b82 matched TU. */
/* FUN_00464a3c (0x464A3C): gives a vector the length 1 and returns the length it had, 0 for one too short. Written from
 * the game's code. */
#include "global.h"

extern "C" {

f32 FUN_00464a3c(Vec3f* v) {
    f32 length = sqrtf(SQ(v->x) + SQ(v->y) + SQ(v->z));
    if (fabsf(length) < 0.0001f) {
        return 0.0f;
    }
    f32 inv = 1.0f / length;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return length;
}
}
