/* armcc 5.04 b82 NON_MATCHING. */
/* SeqPlayerMgr::FUN_00239034 (0x239034): starts a sequence on the fanfare player and fades the others out until it
 * ends; the third argument is the channels left silent, and the fewer play the louder they are (table 0x627908).
 * Written from the game's code. */
#include "global.h"
#include "unk_1b38e8.h"
#include "sound/seq_player_mgr.h"

#ifdef NON_MATCHING
// About 35 words off.
void SeqPlayerMgr::FUN_00239034(u32 seqId, s32 arg1, s32 arg2) {
    u32 fadeFrames;

    if (players[SEQ_PLAYER_FANFARE].seqId == 0x100000E) {
        FUN_001f5850(SEQ_PLAYER_FANFARE, 0.0f, 12);
        FUN_001b3ba4(SEQ_PLAYER_BGM_SUB, SEQ_PLAYER_FANFARE, 23, 1.0f);
        fades[SEQ_PLAYER_BGM_SUB][SEQ_PLAYER_FANFARE][1].active = true;
        FUN_001dc1c0(SEQ_PLAYER_BGM_SUB, seqId, arg1, 15);
        return;
    }

    fadeFrames = 12;
    if (players[SEQ_PLAYER_BGM_MAIN].seqId == 0x100001B) {
        fadeFrames = 2;

        Unk1B38E8Link link(&handles[SEQ_PLAYER_BGM_MAIN]);

        link.Fade(0.0001f, 2);
    }

    if ((seqId == 0x1000022 || seqId == 0x1000039) && players[SEQ_PLAYER_BGM_MAIN].volume < 0.5f) {
        FUN_001f5850(SEQ_PLAYER_BGM_SUB, 0.0f, 12);
        FUN_001b3ba4(SEQ_PLAYER_FANFARE, SEQ_PLAYER_BGM_SUB, 23, 1.0f);
    } else {
        FUN_001f5850(SEQ_PLAYER_BGM_MAIN, 0.001f, fadeFrames / 2);
        FUN_001f5850(SEQ_PLAYER_BGM_SUB, 0.0f, 12);
        if (players[SEQ_PLAYER_BGM_SUB].seqId == 0x100001A) {
            FUN_001b3ba4(SEQ_PLAYER_FANFARE, SEQ_PLAYER_BGM_MAIN, 23, players[SEQ_PLAYER_BGM_MAIN].volume);
            FUN_001b3ba4(SEQ_PLAYER_FANFARE, SEQ_PLAYER_BGM_SUB, 23, players[SEQ_PLAYER_BGM_SUB].volume);
        } else {
            if (players[SEQ_PLAYER_BGM_MAIN].seqId == 0x100001B) {
                FUN_001b3ba4(SEQ_PLAYER_FANFARE, SEQ_PLAYER_BGM_MAIN, 45, 1.0f);
            } else {
                FUN_001b3ba4(SEQ_PLAYER_FANFARE, SEQ_PLAYER_BGM_MAIN, 23, 1.0f);
            }
            FUN_001b3ba4(SEQ_PLAYER_FANFARE, SEQ_PLAYER_BGM_SUB, 23, 1.0f);
        }
    }

    fades[SEQ_PLAYER_FANFARE][SEQ_PLAYER_BGM_MAIN][1].active = true;
    FUN_001dc1c0(SEQ_PLAYER_FANFARE, seqId, arg1, 15);
    if (players[SEQ_PLAYER_BGM_MAIN].seqId == 0x100001B) {
        players[SEQ_PLAYER_BGM_MAIN].volumeStep = 0.0f;
        players[SEQ_PLAYER_BGM_MAIN].unk_2C = 0;
        players[SEQ_PLAYER_BGM_MAIN].unk_00 = 2;
    }

    Unk1B38E8Link link(&handles[SEQ_PLAYER_FANFARE]);

    if (arg2 != -1) {
        link.FUN_001d09bc(arg2, 0.0f, 0);

        f32 volumes[5] = { 0.0f, 2.0f, 1.45f, 1.4f, 1.35f };
        s32 count = 0;

        for (s32 i = 0; i < 4; i++) {
            if ((~arg2 >> i) & 1) {
                count++;
            }
        }
        link.FUN_001d09bc(~arg2, volumes[count], 0);
    } else {
        link.FUN_001d09bc(arg2, 1.0f, 0);
    }
}
#endif
