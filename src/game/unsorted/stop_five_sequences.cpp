/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr::FUN_001f581c (0x1F581C): stops the sequence on each of the five players over the given frames. Written
 * from the game's code. */
#include "global.h"
#include "sound/seq_player_mgr.h"

void SeqPlayerMgr::FUN_001f581c(s32 frames) {
    s32 i;

    for (i = 0; i < 5; i++) {
        StopSequence(i, frames, 1);
    }
}
