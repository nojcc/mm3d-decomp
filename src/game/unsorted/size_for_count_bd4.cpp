/* armcc 5.04 b82 matched TU. */
/* FUN_00122ecc (0x122ECC): the bytes an object takes for a count below 0x1000: 0xBD4, and 16 and 33 for each.
 * Written from the game's code. */
#include "global.h"

extern "C" {

u32 FUN_00122ecc(u32 count) {
    u32 size = 0xBD4;

    if (count != 0) {
        if (count >= 0x1000) {
            return 0;
        }
        size += count * 16;
        size += count * 33;
    }
    return size;
}
}
