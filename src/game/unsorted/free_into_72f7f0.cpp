/* armcc 5.04 b82 matched TU. */
/* FUN_00158150 (0x158150): frees the buffer its argument points to into the heap at DAT_0072f7f0, when there is one,
 * and clears the pointer. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_00158150(void** p) {
    if (*p != NULL) {
        FUN_001dace8(DAT_0072f7f0, *p);
        *p = NULL;
    }
}
}
