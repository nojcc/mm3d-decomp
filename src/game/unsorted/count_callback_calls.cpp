/* armcc 5.04 b82 matched TU. */
/* FUN_00129f3c (0x129F3C): calls its callback with 0x400, when there is one, and counts the calls, wrapping at
 * 0x7FFFFFFF. FUN_00129f80 (0x129F80): calls its callback with 0x401, when there is one, and counts the calls,
 * wrapping at 0x7FFFFFFF. Written from the game's code. */
#include "global.h"
#include "unk_7b2700.h"

extern "C" {

void FUN_00129f3c(void) {
    if (D_007B2700.unk_15C != NULL) {
        D_007B2700.unk_15C(0x400);
    }
    D_007B2700.unk_154 = (D_007B2700.unk_154 + 1) % 0x7FFFFFFF;
}

void FUN_00129f80(void) {
    if (D_007B2700.unk_160 != NULL) {
        D_007B2700.unk_160(0x401);
    }
    D_007B2700.unk_158 = (D_007B2700.unk_158 + 1) % 0x7FFFFFFF;
}
}
