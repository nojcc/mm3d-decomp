/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr::FUN_005a95c8 (0x5A95C8, include/z3Daudio.h): stops the sound one of its handles holds. Written from
 * the game's code. */
#include "global.h"
#include "sound/seq_player_mgr.h"

void SeqPlayerMgr::FUN_005a95c8(s32 index, s32 frames) {
    handles[index].Stop(frames);
}
