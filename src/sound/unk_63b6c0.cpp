/* RVCT 4.1 b1049 matched TU. */
/* The pool at vtable 0x63B6C0 (include/grezzo/class_0063b6c0.h): slot 2 (0x60EC6C), how many blocks are free. The
 * list's count (free_list_count.cpp) follows it, and armlink's --branchnop made the tail call a NOP. No assert string
 * names the file. Written from the game's code. */
#include "grezzo/class_0063b6c0.h"

s32 Unk63B6C0::GetFreeCount() const {
    return freeList.GetCount();
}
