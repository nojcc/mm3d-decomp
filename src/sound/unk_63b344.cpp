/* RVCT 4.1 b1049 matched TU. */
/* The classes at vtables 0x63B344 and 0x63B35C (include/sound/unk_63b344.h): slot 0 of each, which moves finished
 * items to the free list. No assert string names the file, so the name is a placeholder. No zeldaret counterpart. The
 * items' functions are in unk_63b344_items.cpp, as the game calls them out of line. */
#include "sound/unk_63b344.h"

void Unk63B344::FUN_0061c3bc() {
    typedef SoundList<Unk63B344Item, 0x44>::Iterator Iterator;

    for (Iterator it = activeList.list.head.next; it != Iterator(&activeList.list.head);) {
        Iterator cur = it++;

        if (!cur->FUN_005d84c0()) {
            cur->FUN_005d84dc();
            activeList.Remove(cur.Get());
            freeList.PushBack(cur.Get());
        }
    }
}

void Unk63B35C::FUN_0061c420() {
    typedef SoundList<Unk63B35CItem, 0x80>::Iterator Iterator;

    for (Iterator it = activeList.list.head.next; it != Iterator(&activeList.list.head);) {
        Iterator cur = it++;

        if (!cur->FUN_005d9ad0()) {
            cur->FUN_005d9aec();
            activeList.Remove(cur.Get());
            freeList.PushBack(cur.Get());
        }
    }
}
