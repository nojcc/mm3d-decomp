/* armcc 5.04 b82 matched TU. */
/* FUN_005da5e8 (0x5DA5E8): scales 0 to 127 to 0 to 1. Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_005da5e8(u32 value) {
    return value * (1.0f / 127.0f);
}
}
