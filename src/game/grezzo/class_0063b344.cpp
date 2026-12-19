/* armcc 5.04 b82 matched TU. */
/* The classes at vtables 0x63B344 and 0x63B35C (include/grezzo/class_0063b344.h): slot 0 of each, which moves finished
 * items to the free list. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. The items' functions are in class_0063b344_2.cpp, as the game calls them out of line. */
#include "grezzo/class_0063b344.h"

#ifdef NON_MATCHING
// 2 words off, scheduling only: the game loads the next node before it computes the item for the first call; armcc
// computes the item first. The iterator with operator-> is what gets the game's registers and its &head rebuilt each
// pass; with a plain node pointer armcc hoists &head and the item (10 to 18 off).
void Unk63B344::FUN_0061c3bc() {
    for (Unk63B344Iter<Unk63B344Item, 0x44> it = activeList.Begin().node; it != activeList.End().node;) {
        Unk63B344Iter<Unk63B344Item, 0x44> cur = it;

        it.node = it.node->next;
        if (!cur->FUN_005d84c0()) {
            cur->FUN_005d84dc();
            activeList.Remove(cur.node);
            freeList.PushBack(cur.node);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 2 words off, as 0x63B344's slot 0.
void Unk63B35C::FUN_0061c420() {
    for (Unk63B344Iter<Unk63B35CItem, 0x80> it = activeList.Begin().node; it != activeList.End().node;) {
        Unk63B344Iter<Unk63B35CItem, 0x80> cur = it;

        it.node = it.node->next;
        if (!cur->FUN_005d9ad0()) {
            cur->FUN_005d9aec();
            activeList.Remove(cur.node);
            freeList.PushBack(cur.node);
        }
    }
}
#endif
