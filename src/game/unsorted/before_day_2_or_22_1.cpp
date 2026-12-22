/* armcc 5.04 b82 matched TU. */
/* FUN_0052a704 (0x52A704): 1 before day 2, then whether week event flag 22, 0x01 is set. Written from the game's code.
 */
#include "global.h"

extern "C" {

bool FUN_0052a704(void) {
    if (gCommonData.save.day < 2 || CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(22, 0x01))) {
        return true;
    }
    return false;
}
}
