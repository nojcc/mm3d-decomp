/* armcc 5.04 b82 NON_MATCHING. */
/* SeqPlayerMgr::FUN_001dbf14 (0x1DBF14): lowers the sequence players' volumes to a fifth over 30 frames, or puts them
 * back; only the fanfare player's while it plays 0x1000053. Written from the game's code. */
#include "global.h"
#include "sound/seq_player_mgr.h"

#ifdef NON_MATCHING
// About 34 words off.
void SeqPlayerMgr::FUN_001dbf14(s32 arg0, s32 arg1) {
    s32 i;

    if (unk_978 == arg0) {
        return;
    }
    if (!arg0) {
        unk_970 = 0;
    }
    unk_978 = arg0;
    if (FUN_001e0f84(SEQ_PLAYER_FANFARE) == 0x1000053) {
        if (arg0) {
            players[SEQ_PLAYER_FANFARE].savedVolume = players[SEQ_PLAYER_FANFARE].volume;
            players[SEQ_PLAYER_FANFARE].volume *= 0.2f;
            players[SEQ_PLAYER_FANFARE].volumeFrames = 30;
            handles[SEQ_PLAYER_FANFARE].Fade(players[SEQ_PLAYER_FANFARE].volume, 30);
        } else {
            players[SEQ_PLAYER_FANFARE].volume = players[SEQ_PLAYER_FANFARE].savedVolume;
            handles[SEQ_PLAYER_FANFARE].Fade(players[SEQ_PLAYER_FANFARE].volume, 30);
            players[SEQ_PLAYER_FANFARE].volumeFrames = 30;
            players[SEQ_PLAYER_FANFARE].volumeStep = 0.0f;
        }
    } else {
        for (i = 0; i < SEQ_PLAYER_COUNT; i++) {
            if (arg0) {
                if (i == SEQ_PLAYER_BGM_MAIN || i == SEQ_PLAYER_FANFARE || i == SEQ_PLAYER_BGM_SUB) {
                    if (players[i].volume > 0.1f) {
                        players[i].savedVolume = players[i].volume;
                    }
                    players[i].volume *= 0.2f;
                    players[i].volumeFrames = 30;
                    players[i].unk_2C = 0;
                    handles[i].Fade(players[i].volume, 30);
                }
            } else {
                if (i == SEQ_PLAYER_BGM_MAIN || i == SEQ_PLAYER_FANFARE || i == SEQ_PLAYER_BGM_SUB) {
                    if (i == SEQ_PLAYER_BGM_MAIN && (players[SEQ_PLAYER_BGM_SUB].seqId == 0x1000025 ||
                                                     players[SEQ_PLAYER_FANFARE].seqId == 0x1000031 ||
                                                     players[SEQ_PLAYER_FANFARE].seqId == 0x1000071)) {
                        i = SEQ_PLAYER_FANFARE;
                    }
                    players[i].volume = players[i].savedVolume;
                    handles[i].Fade(players[i].volume, 30);
                    players[i].volumeFrames = 30;
                    players[i].volumeStep = 0.0f;
                }
            }
        }
    }
    if (arg0) {
        unk_8E8 = 1;
    } else {
        unk_8E8 = 0;
    }
}
#endif
