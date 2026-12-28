/* armcc 5.04 b82 matched TU. */
/* FUN_0012833c (0x12833C): stores 0x42 and goes on to FUN_00128348, the next function. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_00128348(void); // 0x128348

void FUN_0012833c(u32* out) {
    *out = 0x42;
    FUN_00128348();
}
}
