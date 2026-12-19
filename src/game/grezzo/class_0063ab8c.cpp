/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63AB8C (include/grezzo/class_0063ab8c.h): its slot 5, a tail call into 0x5C3950 after it (the
 * branch is armlink's --branchnop NOP). No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063ab8c.h"

#ifdef NON_MATCHING
// Registers only: the game moves block into r2 first and loads the count last, into r1; armcc loads the count into
// r3 early and moves both at the end (an s32 count made no difference).
void Unk63AB8C::FUN_005c3934(Unk63AB8CBlock* block) {
    entries[current].FUN_005c3950(block->count, block);
}
#endif
