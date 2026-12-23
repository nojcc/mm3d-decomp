/* armcc 5.04 b82 matched TU. */
/* FUN_00220270 (0x220270): returns D_0068FAFC's byte at +0x6C as a float. Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_00220270(void) {
    return *(u8*)(&D_0068FAFC + 0x6C);
}
}
