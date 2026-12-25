/* armcc 5.04 b82 matched TU. */
/* FUN_00180158 (0x180158): divides a signed 64-bit number by a constant, given as the multiplier and the shift a
 * compiler would use for it: the high 64 bits of the product, the number added when the multiplier is negative, the
 * shift, and one more for a negative number. The callers divide times. Written from the game's code; no assert string
 * names the file. */
#include "global.h"

static inline s64 MultiplyHigh(s64 u, s64 v) {
    u64 u0 = u & 0xFFFFFFFF;
    s64 u1 = u >> 32;
    u64 v0 = v & 0xFFFFFFFF;
    s64 v1 = v >> 32;
    u64 w0 = u0 * v0;
    s64 t = u1 * v0 + (w0 >> 32);
    s64 w1 = t & 0xFFFFFFFF;
    s64 w2 = t >> 32;

    w1 = u0 * v1 + w1;
    return u1 * v1 + w2 + (w1 >> 32);
}

extern "C" {

s64 FUN_00180158(const s64* n, s64 magic, s32 shift) {
    s64 q = MultiplyHigh(*n, magic);

    if (magic < 0) {
        q += *n;
    }
    q >>= shift;
    q += (u64)*n >> 63;
    return q;
}
}
