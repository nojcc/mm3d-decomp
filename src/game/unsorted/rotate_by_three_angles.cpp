/* armcc 5.04 b82 matched TU. */
/* FUN_00210660 (0x210660): rotates the matrix by three binary angles: z, then y and x unless they are 0. Written from
 * the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00210660(MtxF* mtx, s32 x, s32 y, s32 z, s32 mode) {
    FUN_0022ae28(mtx, mode, z * (3.14159265f / 32768));
    if (y != 0) {
        FUN_00226120(mtx, MTXMODE_APPLY, y * (3.14159265f / 32768));
    }
    if (x != 0) {
        FUN_0021e974(mtx, MTXMODE_APPLY, x * (3.14159265f / 32768));
    }
}
}
