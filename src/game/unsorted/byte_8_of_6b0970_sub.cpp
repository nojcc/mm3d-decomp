/* armcc 5.04 b82 matched TU. */
/* FUN_001d5ca8 (0x1D5CA8): returns the byte at +8 of the object at +0xC of D_006B0970. Written from the game's code. */
#include "global.h"
#include "unk_6b0970.h"

extern "C" {

u8 FUN_001d5ca8(void) {
    return D_006B0970.unk_C->unk_8;
}
}
