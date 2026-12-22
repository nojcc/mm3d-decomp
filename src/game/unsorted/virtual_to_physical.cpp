/* armcc 5.04 b82 matched TU. */
/* FUN_0013ef14 (0x13EF14): converts an address in 0x14000000-0x1C000000 or 0x1F000000-0x1F600000 to its physical one,
 * else 0. Written from the game's code. */
#include "global.h"

extern "C" {

u32 FUN_0013ef14(u32 addr) {
    u32 phys = 0;

    if (addr - 0x14000000 < 0x8000000) {
        phys = addr + 0xC000000;
    } else if (addr - 0x1F000000 < 0x600000 || addr == 0x1F600000) {
        phys = addr - 0x7000000;
    }
    return phys;
}
}
