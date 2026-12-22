/* armcc 5.04 b82 matched TU. */
/* FUN_00138cf8 (0x138CF8): calls FUN_0014efd0, then FUN_00145a84 on the heap at DAT_0072f7f0. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_0014efd0(void);       // 0x14EFD0
void FUN_00145a84(void* heap); // 0x145A84

void FUN_00138cf8(void) {
    FUN_0014efd0();
    FUN_00145a84(DAT_0072f7f0);
}
}
