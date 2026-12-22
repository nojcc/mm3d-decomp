/* armcc 5.04 b82 matched TU. */
/* FUN_0054b8b0 (0x54B8B0): whether week event flag 55, 0x80 is clear. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_0054b8b0(void) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(55, 0x80))) {
        return false;
    }
    return true;
}
}
