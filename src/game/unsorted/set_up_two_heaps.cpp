/* armcc 5.04 b82 matched TU. */
/* FUN_00110f94 (0x110F94): sets up the two regions, once. Written from the game's code. */
#include "global.h"
#include "unk_7b1558.h"

extern "C" {

void FUN_00110f94(void) {
    if (D_007B1558.isReady == 0) {
        char* a = FUN_0014867c(0x20000);
        char* b = FUN_0014867c(0x30000);
        s32 sa = FUN_001299a4(0x20000);
        s32 sb = FUN_001299a4(0x30000);

        FUN_0011f35c(&D_007B1558.unk_04, a, sa);
        FUN_0011f35c(&D_007B1558.unk_30, b, sb);
        D_007B1558.isReady = 1;
    }
}
}
