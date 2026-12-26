/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d620c (0x5D620C): decodes samples 14 at a time, from eight bytes each, and keeps none of them: it is run for
 * what it leaves in the history. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005d620c(const s16* coefs, s16* history, u32 sampleCount, const u8* data) {
    s16 samples[14];

    for (u32 i = 0; i < sampleCount; i += 14) {
        FUN_005c753c(data, samples, history, coefs, 14);
        data += 8;
    }
}
}
