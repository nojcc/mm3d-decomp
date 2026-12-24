/* armcc 5.04 b82 matched TU. */
/* FUN_0011b02c (0x11B02C): stores its two arguments in the arrays at +0x134 and +0x140 of gNngxState, at the index in
 * its word at +0x124. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0011b02c(u32 a, u32 b) {
    gNngxState.unk_134[gNngxState.unk_124] = a;
    gNngxState.unk_140[gNngxState.unk_124] = b;
}
}
