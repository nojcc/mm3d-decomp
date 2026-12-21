/* armcc 5.04 b82 matched TU. */
/* FUN_005d5ebc: the size of `size` units after an encoding chosen by `mode`: 0 keeps it, 1 doubles it, 3 gives 8 per
 * whole 14 and (rem + 1) / 2 + 1 for a remainder, any other mode 0; called from 0x5D6BF8 and 0x5DAA84. Written from
 * the game's code; no assert string names the file. */
#include "global.h"

extern "C" u32 FUN_005d5ebc(u32 size, s32 mode) {
    u32 ret = 0;

    if (mode == 0) {
        ret = size;
    } else if (mode == 1) {
        ret = size * 2;
    } else if (mode == 3) {
        u32 rem;

        ret = size / 14 * 8;
        rem = size % 14;
        if (rem != 0) {
            ret += (rem + 1) / 2 + 1;
        }
    }
    return ret;
}
