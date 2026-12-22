/* armcc 5.04 b82 matched TU. */
/* FUN_005e80a4 (0x5E80A4): calls FUN_005e7dcc with both arguments unless they are the same, and returns the first.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005e7dcc(void* dest, void* src); // 0x5E7DCC

void* FUN_005e80a4(void* dest, void* src) {
    if (dest == src) {
        return dest;
    }
    FUN_005e7dcc(dest, src);
    return dest;
}
}
