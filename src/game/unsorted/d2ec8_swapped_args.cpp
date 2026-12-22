/* armcc 5.04 b82 matched TU. */
/* FUN_0023ffd0 (0x23FFD0): calls FUN_001d2ec8 with its two arguments swapped, FUN_002312e8 and 1. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_001d2ec8(void* a, void* b, void* c, int d); // 0x1D2EC8
void FUN_002312e8(void);                             // 0x2312E8

void FUN_0023ffd0(void* a, void* b) {
    FUN_001d2ec8(b, a, (void*)FUN_002312e8, 1);
}
}
