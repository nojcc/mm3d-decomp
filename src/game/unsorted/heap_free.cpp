/* armcc 5.04 b82 matched TU. */
/* FUN_00300238 (0x300238): gives a block back to the heap at 0x6A3F20 under its lock, or does nothing for NULL. No
 * assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "grezzo/locked_heap.h"

extern "C" {

void FUN_00300238(void* ptr) {
    if (ptr != NULL) {
        D_006A3F20->Free(ptr);
    }
}
}
