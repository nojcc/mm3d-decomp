/* armcc 5.04 b82 matched TU. */
/* Methods of the sequence player manager (include/z3Daudio.h). No assert string names the file, so the name is a
 * placeholder. No zeldaret counterpart. They are apart from unsorted/seq_player_mgr_wrappers.cpp, whose wrappers call
 * them out of line. The constructor (0x1E0FE8) differs only in the register of a zero (r2 in the game), with
 * SeqPlayerHandle given an inline constructor; that constructor is FUN_00130a20 in unsorted/field_stores.cpp, so it
 * is not written here. */
#include "global.h"

#ifdef NON_MATCHING
// Its bytes match, but config/us/functions.csv has one 216-byte piece at 0x1F5850 that also holds FUN_001f58f0
// (0x1F58F0, which seq_player_mgr_wrappers.cpp calls), so the build cannot place it alone.
void SeqPlayerMgr::FUN_001f5850(s32 playerIndex, f32 volume, s32 frames) {
    if (unk_978 == 1) {
        return;
    }
    if (unk_974 != NULL && (unk_974->unk_AAC & 1)) {
        return;
    }
    if (players[playerIndex].unk_00 == 0) {
        return;
    }
    if (frames <= 0) {
        frames = 1;
    }
    if (playerIndex == 3) {
        if (players[3].seqId == 0x1000087 || players[3].seqId == 0x100008B) {
            return;
        }
    } else if (playerIndex == 0 && fades[3][0][0].active == 1) {
        return;
    }
    players[playerIndex].volumeStep = (volume - players[playerIndex].volume) / frames;
    players[playerIndex].volumeFrames = frames;
    players[playerIndex].unk_04 = players[playerIndex].unk_00;
    players[playerIndex].unk_2C = 1;
}
#endif
