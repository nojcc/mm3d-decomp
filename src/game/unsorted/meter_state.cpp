/* armcc 5.04 b82 matched TU. */
/* FUN_0014fb38: a UI count's state for the screens that call it (0x143790, 0x59ACA8, 0x59B1B0, 0x5A62C8): 2 when the
 * count is zero or less, 1 when it has reached the maximum, else 0. Written from the game's code; no assert string
 * names the file. */
#include "global.h"

extern "C" s32 FUN_0014fb38(s32 count, s32 max) {
    if (count <= 0) {
        return 2;
    }
    if (max <= count) {
        return 1;
    }
    return 0;
}
