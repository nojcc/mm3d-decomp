/* armcc 5.04 b82 matched TU. */
/* FUN_003c034c (0x3C034C): sets week event flag 64, 0x20. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_003c034c(void) {
    SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(64, 0x20));
}
}
