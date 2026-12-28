/* armcc 5.04 b82 matched TU. */
/* FUN_005dc82c (0x5DC82C): count times one more than size. Written from the game's code. */
#include "global.h"

extern "C" {

u32 FUN_005dc82c(u32 size, u32 count) {
    return (size + 1) * count;
}
}
