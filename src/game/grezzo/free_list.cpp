/* armcc 5.04 b82 matched TU. */
/* The free list's push (include/grezzo/class_0063b6c0.h); several pools call it (0x1C2630, 0x5D6A30, 0x5D9688,
 * 0x5DA5E0, 0x616A54). The pop, further on, is in free_list_2.cpp. No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b6c0.h"

void Unk63B6C0FreeList::Push(void* block) {
    *(void**)block = head;
    head = block;
}
