/* armcc 5.04 b82 matched TU. */
/* FUN_001d0344 (0x1D0344): calls FUN_001d649c on D_007C92B8 when the byte its argument points to is set. Written from
 * the game's code. */
#include "global.h"

extern "C" {

extern char D_007C92B8;
void FUN_001d649c(void* p); // 0x1D649C

void FUN_001d0344(u8* flag) {
    if (*flag) {
        FUN_001d649c(&D_007C92B8);
    }
}
}
