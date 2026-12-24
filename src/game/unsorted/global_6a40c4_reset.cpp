/* armcc 5.04 b82 matched TU. */
/* FUN_0015b934 (0x15B934): clears the two words of D_006A40C4 and sets the lock D_007B377C's count to -1. Written from
 * the game's code. */
#include "global.h"
#include "unk_6a40c4.h"

extern "C" {

void FUN_0015b934(void) {
    D_006A40C4.unk_0 = NULL;
    D_006A40C4.unk_4 = NULL;
    D_007B377C.count = -1;
}
}
