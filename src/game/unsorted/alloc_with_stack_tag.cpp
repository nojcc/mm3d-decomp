/* armcc 5.04 b82 matched TU. */
/* FUN_00180818 (0x180818): calls FUN_002ff590 with its argument and the stack address. Written from the game's code. */
#include "global.h"

extern "C" {

void* FUN_002ff590(u32 size, const void* tag); // 0x2FF590

void* FUN_00180818(u32 size) {
    u32 tag;

    return FUN_002ff590(size, &tag);
}
}
