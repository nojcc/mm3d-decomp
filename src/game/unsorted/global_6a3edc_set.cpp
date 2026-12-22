/* armcc 5.04 b82 matched TU. */
/* FUN_00107e38 (0x107E38): whether the word D_006A3EDC is nonzero. Written from the game's code. */
#include "global.h"

extern "C" {

extern void* D_006A3EDC;

bool FUN_00107e38(void) {
    return D_006A3EDC != NULL;
}
}
