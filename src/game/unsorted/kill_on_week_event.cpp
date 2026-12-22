/* armcc 5.04 b82 matched TU. */
/* FUN_002852d0 (0x2852D0): kills the actor when week event flag 55, 0x80 is set. FUN_003e93e4 (0x3E93E4): kills the
 * actor when week event flag 26, 0x08 is set. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_002852d0(Actor* self) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(55, 0x80))) {
        Actor_Kill(self);
    }
}

void FUN_003e93e4(Actor* self) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(26, 0x08))) {
        Actor_Kill(self);
    }
}
}
