/* armcc 5.04 b82 matched TU. */
/* FUN_0012c03c (0x12C03C): calls slot 2 of each of the 17 screens. Written from the game's code. */
#include "grezzo/class_0063a0dc.h"

extern "C" {

void FUN_0012c03c(void) {
    u32 i;

    for (i = 0; i < 17; i++) {
        gUiScreens[i]->vfunc_08();
    }
}
}
