/* armcc 5.04 b82 matched TU. */
/* FUN_00619a74 (0x619A74): clears the doubleword D_0068D338. Written from the game's code. */
#include "global.h"

extern "C" {

extern u64 D_0068D338;

void FUN_00619a74(void) {
    D_0068D338 = 0;
}
}
