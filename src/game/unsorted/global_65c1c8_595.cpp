/* armcc 5.04 b82 matched TU. */
/* FUN_0015e8fc (0x15E8FC): sets D_0065C1C8 to 595. Written from the game's code.
 * FUN_001607cc (0x1607CC): sets it to 0. */
#include "global.h"

extern "C" {

extern u32 D_0065C1C8;

void FUN_0015e8fc(void) {
    D_0065C1C8 = 595;
}

void FUN_001607cc(void) {
    D_0065C1C8 = 0;
}
}
