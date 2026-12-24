/* armcc 5.04 b82 matched TU. */
/* FUN_00136bec (0x136BEC): calls FUN_00148e8c with the bound command list and its five arguments. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_00148e8c(void* p, u32 a, u32 b, u32 c, u32 d, u32 e); // 0x148E8C

void FUN_00136bec(u32 a, u32 b, u32 c, u32 d, u32 e) {
    FUN_00148e8c(gNngxState.boundCmdlist, a, b, c, d, e);
}
}
