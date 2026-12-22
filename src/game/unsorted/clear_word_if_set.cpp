/* armcc 5.04 b82 matched TU. */
/* FUN_0010e7b8 (0x10E7B8): clears the word D_006A44E4 when it is set. FUN_0010edbc (0x10EDBC): clears the word
 * D_006A3DAC when it is set. Written from the game's code. */
#include "global.h"

extern "C" {

extern void* D_006A44E4;

void FUN_0010e7b8(void) {
    if (D_006A44E4 != NULL) {
        D_006A44E4 = NULL;
    }
}

extern void* D_006A3DAC;

void FUN_0010edbc(void) {
    if (D_006A3DAC != NULL) {
        D_006A3DAC = NULL;
    }
}
}
