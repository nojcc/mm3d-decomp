/* RVCT 4.1 b1049 matched TU. */
/* FUN_00136868 (0x136868): passes its arguments on to FUN_00148ab0 with the bound command list. FUN_00136954
 * (0x136954): passes its arguments on to FUN_00148d58 with the bound command list. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00136868(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k) {
    FUN_00148ab0(gNngxState.boundCmdlist, a, b, c, d, e, f, g, h, i, j, k);
}

void FUN_00136954(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    FUN_00148d58(gNngxState.boundCmdlist, a, b, c, d, e, f, g, h);
}
}
