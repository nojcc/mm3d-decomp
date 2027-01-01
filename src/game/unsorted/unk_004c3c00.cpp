/* armcc 5.04 b82 matched TU. */
/* Turns a matrix of the caller's about y by a binary angle: FUN_004c3c00 (0x4C3C00). Written from the game's code. */
#include "global.h"

extern "C" {

// FUN_004c3c00 (0x4C3C00): mm's Matrix_RotateYS with MTXMODE_APPLY on a matrix of the caller's, out of line.
void FUN_004c3c00(MtxF* mtx, s16 y) {
    Mtx_RotateYSInline(mtx, y, MTXMODE_APPLY);
}
}
