/* armcc 5.04 b82 matched TU. */
/* FUN_0015b8f0 (0x15B8F0): clears the two function pointers of D_006A40BC. Written from the game's code. */
#include "global.h"
#include "unk_6a40bc.h"

extern "C" {

void FUN_0015b8f0(void) {
    D_006A40BC.unk_0 = NULL;
    D_006A40BC.unk_4 = NULL;
}
}
