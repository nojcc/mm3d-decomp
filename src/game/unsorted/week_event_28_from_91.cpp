/* armcc 5.04 b82 matched TU. */
/* FUN_001ae0d8 (0x1AE0D8): when a week event flag is set and neither 28_08 nor 28_10 is, sets 28_08 or 28_10 by the
 * bits 4 and 8 of byte 91, each with 90_08 and 51_02. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001ae0d8(u32 flag) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(28, 0x08))) {
        return;
    }
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(28, 0x10))) {
        return;
    }
    if (WEEKEVENTREG(flag >> 8) & flag) {
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(91, 0x04))) {
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(28, 0x08));
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(90, 0x08));
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(51, 0x02));
        }
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(91, 0x08))) {
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(28, 0x10));
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(90, 0x08));
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(51, 0x02));
        }
    }
}
}
