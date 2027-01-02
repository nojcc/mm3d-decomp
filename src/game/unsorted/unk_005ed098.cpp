/* armcc 5.04 b82 matched TU. */
#include "global.h"

extern "C" {

// FUN_005ed098 (0x5ED098). Written from the game's code: where an OpenGL blend factor is in this list, or 1 (GL_ONE's
// place) when it is not in it. The game loads the whole list at once (0x5ED0A0, 0x5ED0A4), as a local array.
u8 FUN_005ed098(u16 factor) {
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

    return 1;
}
}
