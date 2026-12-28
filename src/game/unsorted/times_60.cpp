/* armcc 5.04 b82 matched TU. */
/* FUN_001560c8 (0x1560C8): the size of a count of 0x60-byte entries. Its callers (0x140064, 0x140298) pass the
 * object of FUN_001cca4c first, which it does not read. Written from the game's code. */
#include "global.h"

extern "C" {
s32 FUN_001560c8(void* unk, s32 count) {
    return count * 0x60;
}
}
