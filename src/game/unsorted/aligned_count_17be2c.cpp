/* armcc 5.04 b82 matched TU. */
/* FUN_0016ab64 (0x16AB64): returns what FUN_0017be2c returns for its first word and 32, less 24 and rounded down to 32,
 * or 0 when it is below 24. Written from the game's code. */
#include "global.h"

extern "C" {

u32 FUN_0017be2c(void* a, s32 b); // 0x17BE2C

u32 FUN_0016ab64(void** self) {
    u32 n = FUN_0017be2c(*self, 32);

    if (n < 24) {
        return 0;
    }
    return (n - 24) & ~31;
}
}
