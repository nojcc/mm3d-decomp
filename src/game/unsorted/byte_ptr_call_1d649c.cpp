/* armcc 5.04 b82 matched TU. */
/* FUN_001d0344 (0x1D0344): calls FUN_001d649c on D_007C92B8 when the byte its argument points to is set. Written from
 * the game's code. */
#include "sdk/sound.h"

extern "C" {

void FUN_001d0344(u8* flag, s32 i, s32* samples) {
    if (*flag) {
        FUN_001d649c(&D_007C92B8, i, samples);
    }
}
}
