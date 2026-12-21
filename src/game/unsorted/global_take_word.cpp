/* armcc 5.04 b82 matched TU. */
/* FUN_001366b4 (0x1366B4): returns the word at D_006A3A90 and clears it (callers 0x11B184 and 0x129CC8). Written
 * from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

extern u32 D_006A3A90;

u32 FUN_001366b4(void) {
    u32 value = D_006A3A90;

    D_006A3A90 = 0;
    return value;
}
}
