/* armcc 5.04 b82 matched TU. */
/* FUN_0014e9f0 (0x14E9F0): calls FUN_0016239c on the heap at D_0079C874 and clears the byte at D_006890E0. Written from
 * the game's code. */
#include "global.h"

extern "C" {

extern char D_0079C874;
extern u8 D_006890E0;
void FUN_0016239c(void* heap); // 0x16239C

void FUN_0014e9f0(void) {
    FUN_0016239c(&D_0079C874);
    D_006890E0 = 0;
}
}
