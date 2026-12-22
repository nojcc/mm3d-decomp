/* armcc 5.04 b82 matched TU. */
/* FUN_0022452c (0x22452C): multiplies src by mtx into dest (FUN_00224540), with the matrix first. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_0022452c(MtxF* mtx, Vec3f* src, Vec3f* dest) {
    FUN_00224540(dest, mtx, src);
}
}
