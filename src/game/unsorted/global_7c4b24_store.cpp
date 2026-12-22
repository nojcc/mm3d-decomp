/* armcc 5.04 b82 matched TU. */
/* FUN_001c3e60 (0x1C3E60): stores its second argument in halfword N of D_007C4B24. Written from the game's code. */
#include "global.h"

extern "C" {

extern u16 D_007C4B24[];

void FUN_001c3e60(s32 index, u16 value) {
    D_007C4B24[index] = value;
}
}
