/* armcc 5.04 b82 matched TU. */
/* FUN_00618740 (0x618740): fills the two words its first argument points to with its second argument's low byte.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00618740(u32* dst, u32 value) {
    value &= 0xFF;
    value |= value << 8;
    value |= value << 16;
    dst[0] = value;
    dst[1] = value;
}
}
