/* armcc 5.04 b82 matched TU. */
/* FUN_001f5684 (0x1F5684): hands the matrix its second argument points to and the one its first does to FUN_001e0064,
 * and returns 0. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001e0064(MtxF* dest, MtxF* src); // 0x1E0064

s32 FUN_001f5684(MtxF* src, MtxF* dest) {
    FUN_001e0064(dest, src);
    return 0;
}
}
