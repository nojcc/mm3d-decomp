/* RVCT 4.1 b1049. */
/* Unk5D4138::FUN_00155078 (0x155078; include/sound/player.h), which FUN_00155050 calls out of line. The names are
 * placeholders. Written from the game's code. */
#include "sound/player.h"

#ifdef NON_MATCHING
// About 20 words off: how the player's own priority is limited, and registers. The same with a walk that returns the
// position, and with the priority worked out once before it.
void Unk5D4138::FUN_00155078(Unk193F34* player) {
    typedef SoundList<Unk193F34, 0x104>::Iterator Iterator;

    Iterator it = unk_0C.list.head.next;

    for (; it != Iterator(&unk_0C.list.head); it++) {
        s32 priority = CLAMP(player->unk_99 + player->unk_30.unk_20, 0, 127);

        if (unk_58) {
            if (priority <= SoundClamp<s32>(it->unk_99 + it->unk_30.unk_20, 0, 127)) {
                break;
            }
        } else if (priority < SoundClamp<s32>(it->unk_99 + it->unk_30.unk_20, 0, 127)) {
            break;
        }
    }
    unk_0C.Insert(it, player);
}
#endif
