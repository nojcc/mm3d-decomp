/* armcc 5.04 b82 matched TU. */
/* FUN_005018c8 (0x5018C8): frees the two objects of each of three arrays. The call on each of the first array's is
 * a NOP in the game (symbols/removed.csv). Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005018c8(void** arg0, void** arg1, void** arg2) {
    for (s32 i = 0; i < 2; i++) {
        FUN_001b6574(FUN_001df8b8(), arg2[i]);
        arg2[i] = NULL;
        if (arg1[i] != NULL) {
            FUN_001c4514(arg1[i]);
            FUN_001dace8(D_0072F7F0, arg1[i]);
            arg1[i] = NULL;
        }
        if (arg0[i] != NULL) {
            RemovedCall(arg0[i]);
            FUN_001dace8(D_0072F7F0, arg0[i]);
            arg0[i] = NULL;
        }
    }
}
}
