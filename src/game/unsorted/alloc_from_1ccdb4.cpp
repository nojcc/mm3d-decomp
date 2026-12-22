/* armcc 5.04 b82 matched TU. */
/* FUN_00140ba4 (0x140BA4): allocates its second argument's size from FUN_001ccdb4's allocator. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void* FUN_00140ba4(void* arg0, uint32_t size) {
    return FUN_001ccdb4()->Alloc(size);
}
}
