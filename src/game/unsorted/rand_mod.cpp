/* armcc 5.04 b82 matched TU. */
/* FUN_005182a0 (0x5182A0): a random number below range, from Rand_Next's top 31 bits. Its own unit, so Rand_Next
 * (src/game/qrand.cpp) stays a call. The modulo calls __aeabi_uidivmod (0x1D8820). Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

u32 FUN_005182a0(u32 range) {
    return (Rand_Next() >> 1) % range;
}
}
