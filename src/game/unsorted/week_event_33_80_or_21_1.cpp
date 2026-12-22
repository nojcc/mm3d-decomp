/* armcc 5.04 b82 matched TU. */
/* FUN_0054b890 (0x54B890): whether week event flag 33, 0x80 or 21, 0x01 is set. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_0054b890(void) {
    return CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(33, 0x80)) || CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(21, 0x01));
}
}
