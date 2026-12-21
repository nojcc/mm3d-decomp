/* armcc 5.04 b82 matched TU. */
/* FUN_001c5fa8: a buffer's next capacity for `size` bytes: 16 below 8, `size` rounded up to 1 KB from 1 KB, else
 * twice the current capacity when that is enough, or `size`. Called from the message code (0x1B94AC, 0x1BA788) and
 * 0x199B50. Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" u32 FUN_001c5fa8(u32 capacity, u32 size) {
    if (size < 8) {
        return 16;
    }
    if (size >= 1024) {
        return (size + 1023) / 1024 * 1024;
    }
    if (size < capacity * 2) {
        return capacity * 2;
    }
    return size;
}
