/* armcc 5.04 b82 matched TU. */
/* FUN_00140960 (0x140960): *dest = *src, and returns dest. Written from the game's code. */
#include "grezzo/class_0063bce4.h"

extern "C" {

static inline void Row_Set(f32* row, f32 x, f32 y, f32 z, f32 w) {
    row[0] = x;
    row[1] = y;
    row[2] = z;
    row[3] = w;
}

Unk63BCE4Mtx* FUN_00140960(Unk63BCE4Mtx* dest, const Unk63BCE4Mtx* src) {
    Row_Set(dest->m[0], src->m[0][0], src->m[0][1], src->m[0][2], src->m[0][3]);
    Row_Set(dest->m[1], src->m[1][0], src->m[1][1], src->m[1][2], src->m[1][3]);
    Row_Set(dest->m[2], src->m[2][0], src->m[2][1], src->m[2][2], src->m[2][3]);
    return dest;
}
}
