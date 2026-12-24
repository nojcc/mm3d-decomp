/* armcc 5.04 b82 matched TU. */
/* FUN_001299ec (0x1299EC): stores its argument at +0x38 of the bound command list, when there is one.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001299ec(u32 value) {
    if (gNngxState.boundCmdlist != NULL) {
        gNngxState.boundCmdlist->unk_38 = value;
    }
}
}
