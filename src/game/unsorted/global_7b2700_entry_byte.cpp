/* armcc 5.04 b82 matched TU. */
/* FUN_0012947c (0x12947C): sets the byte at +0x3C of the bound command list for N of -1, else the byte at +1 of request
 * N - 1, when a list is bound. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0012947c(s32 index) {
    GxCmdlist* list = gNngxState.boundCmdlist;

    if (list != NULL) {
        if (index == -1) {
            list->unk_3C = 1;
        } else {
            list->requests[index - 1].unk_01 = 1;
        }
    }
}
}
