/* armcc 5.04 b82 matched TU. */
/* FUN_00224718 (0x224718): returns whether FUN_00236bb0 gives a value other than 0 for its arguments swapped. Written
 * from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00236bb0(void* a, void* b); // 0x236BB0

s32 FUN_00224718(void* a, void* b) {
    return FUN_00236bb0(b, a) != 0;
}
}
