/* RVCT 4.1 b1049 matched TU. */
/* FUN_00180aec (0x180AEC): adds a request to the command list. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00180aec(u32 b, u32 a, u32 c) {
    GxCmdlist* list = gNngxState.boundCmdlist;
    GxRequest* r = &list->requests[list->requestCount];

    r->type = 0;
    r->args[0] = a;
    r->args[1] = b;
    r->args[2] = c;
    FUN_0012f7d0();
    list->requestCount++;
    if (gNngxState.runningCmdlist == list && gNngxState.unk_012 != 0 && gNngxState.unk_011 == 0) {
        gNngxState.unk_011 = 1;
        FUN_00148fac();
    }
    FUN_0012f7e0();
}
}
