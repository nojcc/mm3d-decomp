/* armcc 5.04 b82 matched TU. */
/* FUN_001bb148 (0x1BB148): returns 0 unless register 185 is 8, when it calls FUN_00198708 on itself and returns 1.
 * Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001bb148(void* self) {
    if (gRegEditor->data[185] == 8) {
        FUN_00198708(self);
        return 1;
    }
    return 0;
}
}
