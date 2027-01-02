/* armcc 5.04 b82 matched TU. */
#include "global.h"

extern "C" {

// FUN_005ecf8c (0x5ECF8C). Written from the game's code: where an OpenGL blend factor is in this list, or 0 (GL_ZERO's
// place) when it is not in it. The game loads the whole list at once (0x5ECF94, 0x5ECF98), as a local array.
u8 FUN_005ecf8c(u16 factor) {
    u16 factors[] = {
        0x0000, 0x0001, 0x0300, 0x0301, 0x0306, 0x0307, 0x0302, 0x0303,
        0x0304, 0x0305, 0x8001, 0x8002, 0x8003, 0x8004, 0x0308,
    };
    s32 i;

    for (i = 0; i < ARRAY_COUNT(factors); i++) {
        if (factors[i] == factor) {
            return i;
        }
    }

    return 0;
}
}
