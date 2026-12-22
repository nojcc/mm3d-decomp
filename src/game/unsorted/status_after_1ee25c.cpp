/* armcc 5.04 b82 matched TU. */
/* FUN_0017fa04 (0x17FA04): calls FUN_0013d300 when FUN_001ee25c returns 2, then returns 0x3F800 when FUN_00162550 says
 * so, else what FUN_00192f1c returns for 6 and 16. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001ee25c(void);         // 0x1EE25C
void FUN_0013d300(void);        // 0x13D300
bool FUN_00162550(void);        // 0x162550
s32 FUN_00192f1c(s32 a, s32 b); // 0x192F1C

s32 FUN_0017fa04(void) {
    if (FUN_001ee25c() == 2) {
        FUN_0013d300();
    }
    if (FUN_00162550()) {
        return 0x3F800;
    }
    return FUN_00192f1c(6, 16);
}
}
