/* RVCT 4.1 b1049 matched TU. */
/* FUN_002ff594 (0x2FF594): allocates a block from the heap at 0x6A3F20 under its lock (include/grezzo/locked_heap.h).
 * No assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "grezzo/locked_heap.h"

static inline LockedHeap* GetHeap(void) {
    return D_006A3F20;
}

extern "C" {

void* FUN_002ff594(u32 size) {
    return GetHeap()->Alloc(size, 4);
}
}
