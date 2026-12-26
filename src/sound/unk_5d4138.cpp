/* RVCT 4.1 b1049 matched TU. */
/* The settings several sound players share (include/sound/player.h): takes a player out of both lists, and tells
 * whether another can be added. Its own file, as Unk193F34::vfunc_10 calls the first out of line. The names are
 * placeholders. Written from the game's code. */
#include "sound/player.h"

#ifdef NON_MATCHING
// 4 words off: the order of the two arguments of each Remove. The same calling the list directly. With the lists in
// local pointers the saved registers swap as well.
void Unk5D4138::FUN_005d4138(Unk193F34* player) {
    unk_0C.Remove(player);
    unk_00.Remove(player);
    FUN_005d416c(player, this);
}
#endif

static inline s32 GetClampedPriority(const Unk193F34* player) {
    return CLAMP(player->unk_99 + player->unk_50, 0, 127);
}

bool Unk5D4138::FUN_005d10ac(s32 priority) {
    if (unk_30 == 0) {
        return false;
    }
    if (unk_30 > unk_00.list.count) {
        return true;
    }

    // The first in the second list, which is kept by priority.
    Unk193F34* player = unk_0C.GetFirst();

    if (player == NULL) {
        return false;
    }
    if (unk_58) {
        if (priority <= GetClampedPriority(player)) {
            return false;
        }
    } else {
        if (GetClampedPriority(player) > priority) {
            return false;
        }
    }
    return true;
}
