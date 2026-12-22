/* armcc 5.04 b82 matched TU. */
/* FUN_00114f14 (0x114F14): gets a frustum's near and far planes and its edges back from its projection matrix. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk114F14 {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 right;
    /* 0x08 */ f32 bottom;
    /* 0x0C */ f32 top;
    /* 0x10 */ f32 zNear;
    /* 0x14 */ f32 zFar;
} Unk114F14;

extern "C" {

void FUN_00114f14(Unk114F14* dest, f32 (*mtx)[4]) {
    f32 scale;

    dest->zNear = mtx[2][3] / mtx[2][2];
    dest->zFar = mtx[2][3] / (mtx[2][2] - 1.0f);
    scale = mtx[2][3] / (mtx[0][0] * mtx[2][2]);
    dest->left = (mtx[0][2] - 1.0f) * scale;
    dest->right = (mtx[0][2] + 1.0f) * scale;
    scale = mtx[2][3] / (mtx[1][1] * mtx[2][2]);
    dest->top = (mtx[1][2] + 1.0f) * scale;
    dest->bottom = (mtx[1][2] - 1.0f) * scale;
}
}
