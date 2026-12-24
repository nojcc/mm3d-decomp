/* armcc 5.04 b82 matched TU. */
/* FUN_00140d18 (0x140D18): calls FUN_00157270 when its second argument is 0, else FUN_00157118 with D_006A3A1E.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00140d18(void* arg0, s32 arg1, void* arg2) {
    if (arg1 == 0) {
        FUN_00157270(arg0, arg1, arg2);
        return;
    }
    FUN_00157118(arg0, arg2, D_006A3A1E);
}
}
