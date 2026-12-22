/* armcc 5.04 b82 matched TU. */
/* FUN_0028f850 (0x28F850): whether week event flag 9, 0x80 is set and flag 23, 0x20 is clear. Written from the game's
 * code. */
#include "global.h"

extern "C" {

bool FUN_0028f850(void) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(9, 0x80)) && !CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(23, 0x20))) {
        return true;
    }
    return false;
}
}
