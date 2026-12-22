/* armcc 5.04 b82 matched TU. */
/* FUN_0012f8f4 (0x12F8F4): whether FUN_0013f438 returns 1. Written from the game's code. */
#include "global.h"

extern "C" {

uint32_t FUN_0013f438(void); // 0x13F438

bool FUN_0012f8f4(void) {
    return FUN_0013f438() == 1;
}
}
