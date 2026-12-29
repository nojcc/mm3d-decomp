/* armcc 5.04 b82 matched TU. */
/* FUN_005a9b54 (0x5A9B54): plays the sequence on player 0 unless it is the one playing, keeping that one's id by its
 * flags. Written from the game's code. */
#include "global.h"
#include "sound/seq_player_mgr.h"

extern "C" {

void SeqPlayerMgr::FUN_005a9b54(s32 seqId) {
    s32 current = FUN_001e0f84(0);

    if (current == -1) {
        current = 0x1000000;
    }
    if (current != seqId) {
        FUN_0020e884(3);
        if (!(D_006A0DEC[current & 0xFF] & 8)) {
            unk_950 = current;
        }
        FUN_0015d050(seqId);
        FUN_001f5850(0, 1.0f, 0);
    }
}
}
