/* armcc 5.04 b82 matched TU. */
/* FUN_001ee494 (0x1EE494): hands its argument to FUN_001ee4b4 with FUN_001f19e8's object, when it is set. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_001ee494(void* model) {
    if (model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), model);
    }
}
}
