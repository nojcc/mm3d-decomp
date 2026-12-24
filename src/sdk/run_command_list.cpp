/* RVCT 4.1 b1049 matched TU. */
/* nngxRunCmdlist (0x15BAB8): starts running the bound command list. Written from the game's code. */
#include "global.h"

extern "C" {

void nngxRunCmdlist(void) {
    GxCmdlist* list = gNngxState.boundCmdlist;

    if (list == NULL) {
        return;
    }
    if (gNngxState.unk_011) {
        return;
    }
    gNngxState.runningCmdlist = list;
    gNngxState.unk_012 = 1;
    if (list->requestsDone < list->requestCount) {
        gNngxState.unk_011 = 1;
        if (list->state == 0x300) {
            FUN_0012f7d0();
            FUN_00148fac();
            FUN_0012f7e0();
        }
    }
}
}
