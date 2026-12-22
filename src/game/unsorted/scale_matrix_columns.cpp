/* armcc 5.04 b82 matched TU. */
/* FUN_005ee038 (0x5EE038): scales a matrix's three columns by a vector. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005ee038(f32 mtx[3][3], Vec3f* scale) {
    mtx[0][0] *= scale->x;
    mtx[1][0] *= scale->x;
    mtx[2][0] *= scale->x;
    mtx[0][1] *= scale->y;
    mtx[1][1] *= scale->y;
    mtx[2][1] *= scale->y;
    mtx[0][2] *= scale->z;
    mtx[1][2] *= scale->z;
    mtx[2][2] *= scale->z;
}
}
