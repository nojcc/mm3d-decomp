/* RVCT 4.1 b1049 matched TU. */
/* The free list's count (include/grezzo/class_0063b6c0.h, 0x60EC74). Its own unit, so that armcc does not inline it
 * into the pool's slot 2. Written from the game's code. */
#include "grezzo/class_0063b6c0.h"

s32 Unk63B6C0FreeList::GetCount() const {
    s32 count = 0;

    for (void* block = head; block != NULL; block = *(void**)block) {
        count++;
    }
    return count;
}
