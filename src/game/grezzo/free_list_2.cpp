/* armcc 5.04 b82 matched TU. */
/* The free list's pop (include/grezzo/class_0063b6c0.h); its push is in free_list.cpp. No assert string names the file,
 * so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b6c0.h"

void* Unk63B6C0FreeList::Pop() {
    void* block = head;

    if (block != NULL) {
        head = *(void**)block;
    }
    return block;
}
