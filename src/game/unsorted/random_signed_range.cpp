/* armcc 5.04 b82 matched TU. */
/* FUN_00519eb4 (0x519EB4): returns a random whole number from -range to range - 1. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00519eb4(u32 range) {
    return (Rand_Next() >> 1) % (range * 2) - range;
}
}
