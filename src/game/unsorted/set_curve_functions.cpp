/* armcc 5.04 b82 matched TU. */
/* FUN_00156100 (0x156100): clears the table of curve functions and sets its first five. Written from the game's code:
 * no zeldaret counterpart. */
#include "global.h"

extern "C" {

void FUN_00156100(void) {
    memset(D_007C45E0, 0, sizeof(D_007C45E0));
    D_007C45E0[0] = FUN_0016689c;
    D_007C45E0[1] = FUN_00166838;
    D_007C45E0[2] = FUN_00166898;
    D_007C45E0[3] = FUN_0016681c;
    D_007C45E0[4] = FUN_001667fc;
}
}
