/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/audio/code_8019AF00.c. No assert string names this file, so its name is a placeholder.
 * SeqPlayerMgr::FUN_001c0438 (0x1C0438) is mm's Audio_PlaySequenceInCutscene. MM3D calls the manager's own methods
 * (0x1C0468, 0x1C0498, 0x1C04B4) and FUN_001c902c, which gets the manager itself (0x1C047C), where mm queues sequence
 * commands. The main player's last argument is 15, mm's 7 and SEQ_IO_VAL_NONE (0x1C0480), and StopSequence takes one
 * more argument (0x1C04A8). There is no SEQ_FLAG_NO_AMBIENCE case (0x1C0480), and the two volume scales are not set
 * (0x1C0498 to 0x1C04B4). */
#include "global.h"
#include "sound/seq_player_mgr.h"

void SeqPlayerMgr::FUN_001c0438(s32 seqId) {
    if (D_006A0DEC[seqId & 0xFF] & SEQ_FLAG_FANFARE) {
        FUN_00239034(seqId, 1, -1);
    } else if (D_006A0DEC[seqId & 0xFF] & SEQ_FLAG_FANFARE_KAMARO) {
        FUN_001c902c(seqId);
    } else {
        FUN_001dc1c0(SEQ_PLAYER_BGM_MAIN, seqId, 0, 15);
        StopSequence(SEQ_PLAYER_FANFARE, 0, 1);
    }
}
