/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/audio/code_8019AF00.c. No assert string names this file, so its name is a placeholder.
 * SeqPlayerMgr::FUN_00223588 is mm's Audio_SetSequenceMode. mm queues sequence commands, MM3D calls the manager's own
 * methods. MM3D's:
 * - the enemy music starts first, through FUN_001dc1c0 with 30 and 15 and without mm's 0x800, and its volume is set
 *   after, over 30 frames (0x223660, 0x223678), where mm works out the fade; the main music's volume is 1 less the
 *   enemy music's (0x22369C) and no channels are split
 * - unk_8F8 is compared with 1 (0x2235B8), where mm tests it; the sequence id is compared with 0x1000001 (0x22367C),
 *   where mm has >= the next id; StopSequence takes one more argument (0x2236A8)
 * - the fades are 30 frames, where mm's are 10 (0x2236B8, 0x2236C8); a mode of 3 also becomes 0 as the enemy music
 * stops (0x2236C4)
 * - the flag is set with | (0x2236A0), mm adds it; the frames still and moving are 45 and 30 (0x22375C, 0x223768),
 *   mm's 30 and 20; the sequence's IO port is not set at the end (0x223770)
 * - where mm queues the enemy music again, the game has a NOP after it loads 0x31E001A (0x223720), a call the linker
 *   removed (RemovedCall in symbols/removed.csv). The word reads as mm's command: player 3, 30 frames, sequence 0x1A.
 */
#include "global.h"
#include "sound/seq_player_mgr.h"

extern "C" {

void SeqPlayerMgr::FUN_00223588(s32 seqMode) {
    u8 volumeFadeOutTimer;
    u32 seqId;

    if (unk_950 == -1) {
        if (unk_904 || unk_8F8 == 1) {
            seqMode = 3;
        }

        seqId = FUN_001e0f84(0);

        if (seqId == -1 || (D_006A0DEC[seqId & 0xFF] & 1) || (unk_8DC & 0x7F) == 1) {
            if (seqMode != (unk_8DC & 0x7F)) {
                if (seqMode == 1) {
                    FUN_001dc1c0(3, NA_BGM_ENEMY, 30, 15);
                    FUN_001f5850(3, unk_958, 30);

                    if (seqId > 0x1000001) {
                        FUN_001f5850(0, 1.0f - unk_958, 30);
                    }
                } else if ((unk_8DC & 0x7F) == 1) {
                    StopSequence(3, 30, 1);

                    if (seqMode == 3) {
                        seqMode = 0;
                        volumeFadeOutTimer = 0;
                    } else {
                        volumeFadeOutTimer = 30;
                    }

                    FUN_001f5850(0, 1.0f, volumeFadeOutTimer);
                }

                unk_8DC = seqMode | 0x80;
            } else {
                if (seqMode == 1) {
                    if (FUN_001e0f84(3) == -1 && seqId != -1 && (D_006A0DEC[seqId & 0xFF] & 1)) {
                        RemovedCall((void*)0x31E001A);
                        unk_8DC = seqMode | 0x80;
                    }
                }
            }
        } else {
            if (seqMode == 0) {
                if (unk_8DC == 2) {
                    unk_8E4 = 0;
                }
                unk_8E0 = 0;
                unk_8E4++;
            } else {
                unk_8E0++;
            }

            if (seqMode == 2 && unk_8E0 < 45 && unk_8E4 > 30) {
                seqMode = 0;
            }

            unk_8DC = seqMode;
        }
    }
}
}
