/* armcc 5.04 b82 matched TU. */
/* FUN_0013ce48: clamps six s16 values in place (the first two to at least 40 and 36, the last three to at most
 * 145; the third is left alone). Called from 0x121DE0 and 0x12EAFC. Written from the game's code; no assert string
 * names the file. */
#include "global.h"

extern "C" void FUN_0013ce48(s16* values) {
    if (values[0] < 40) {
        values[0] = 40;
    }
    if (values[1] < 36) {
        values[1] = 36;
    }
    if (values[3] > 145) {
        values[3] = 145;
    }
    if (values[4] > 145) {
        values[4] = 145;
    }
    if (values[5] > 145) {
        values[5] = 145;
    }
}
