/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr::FUN_00191a18 (0x191A18): fades a player's sound to a volume over 30 frames, takes it in or out of its
 * state 1 as the volume is 0 or not, and keeps the volume. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "sound/seq_player_mgr.h"

void SeqPlayerMgr::FUN_00191a18(s32 index, f32 volume) {
    if (volume != 0.0f) {
        if (handles[index].FUN_00135ff8()) {
            handles[index].FUN_00165628(false, 0);
        }
    } else {
        if (!handles[index].FUN_00135ff8()) {
            handles[index].FUN_00165628(true, 0);
        }
    }

    handles[index].Fade(volume, 30);
    players[index].volume = volume;
}
