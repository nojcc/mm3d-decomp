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

MtxF* FUN_00140960(MtxF* dest, const MtxF* src) {
    Row_Set(dest->mf[0], src->mf[0][0], src->mf[0][1], src->mf[0][2], src->mf[0][3]);
    Row_Set(dest->mf[1], src->mf[1][0], src->mf[1][1], src->mf[1][2], src->mf[1][3]);
    Row_Set(dest->mf[2], src->mf[2][0], src->mf[2][1], src->mf[2][2], src->mf[2][3]);
    return dest;
}
}
