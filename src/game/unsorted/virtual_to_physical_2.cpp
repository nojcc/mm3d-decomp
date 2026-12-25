/* armcc 5.04 b82 matched TU. */
/* FUN_0013ef10 (0x13EF10): calls FUN_0013ef14, the function after it, so armlink's --branchnop made its tail branch a
 * NOP. In a file apart from it, as armcc inlines a function its file defines. Written from the game's code. */
#include "global.h"

extern "C" {

u32 FUN_0013ef10(u32 addr) {
    return FUN_0013ef14(addr);
}
}
