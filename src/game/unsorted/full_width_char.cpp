/* armcc 5.04 b82 matched TU. */
/* FUN_00608e78: an ASCII character from ' ' to '~' as its full-width form (U+3000, U+FF01, ...) from the table at
 * 0x61FB28; any other character unchanged. Called from 0x5B6FC0, 0x5B93C0, 0x6087F8 and 0x6088E0. Written from the
 * game's code; no assert string names the file. */
#include "global.h"

extern const u16 D_0061FB28[0x5F]; // full-width forms of ' ' to '~'

extern "C" u16 FUN_00608e78(u16 c) {
    if ((u32)(c - ' ') < 0x5F) { // one test of the table's index, which has 0x5F entries
        return D_0061FB28[c - ' '];
    }
    return c;
}
