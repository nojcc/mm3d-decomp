/* armcc 5.04 b82 matched TU. */
/* FUN_005c6e80 (0x5C6E80): calls FUN_001622ec when D_006A3F08 is 0, and returns D_006A3F08. Written from the game's
 * code. */
#include "global.h"

extern "C" {

extern void* D_006A3F08;
void FUN_001622ec(void); // 0x1622EC

void* FUN_005c6e80(void) {
    if (D_006A3F08 == NULL) {
        FUN_001622ec();
    }
    return D_006A3F08;
}
}
