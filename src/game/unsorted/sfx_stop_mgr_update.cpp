/* armcc 5.04 b82 matched TU. */
/* SfxStopMgr::FUN_00120c18 (0x120C18): moves the listener, then updates each entry with a position, up to the highest
 * bit set in the mask: one with a sound is given play and updated, one without loses the position and its bit. Then
 * FUN_00120cb8 runs. Written from the game's code. */
#include "global.h"

void SfxStopMgr::FUN_00120c18(PlayState* play) {
    s32 i;
    u32 bits = activeEntries;

    FUN_00124914(unk_3C, unk_1A8C);
    for (i = 0; i < 24; i++, bits >>= 1) {
        if (bits == 0) {
            break;
        }
        if (entries[i].pos != NULL) {
            if (entries[i].sound != NULL) {
                entries[i].unk_EC = play;
                FUN_001b311c(&entries[i]);
            } else {
                FUN_001c0390(&entries[i], NULL);
                activeEntries &= ~(1 << i);
            }
        }
    }
    FUN_00120cb8();
}
