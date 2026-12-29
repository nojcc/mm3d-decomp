/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr::FUN_001796a4 (0x1796A4): when the id at +0x94C changes, calls FUN_00188294 with 8 for id 0x1000001,
 * hands the id to FUN_001918dc and stores it. Written from the game's code. */
#include "global.h"
#include "sound/seq_player_mgr.h"

extern "C" {
void FUN_00188294(s32 arg);                            // 0x188294
void FUN_001918dc(SeqPlayerMgr* mgr, s32 id, s32 arg); // 0x1918DC
}

void SeqPlayerMgr::FUN_001796a4(s32 id, s32 arg1) {
    if (unk_94C != id) {
        if (id == 0x1000001) {
            FUN_00188294(8);
        }
        FUN_001918dc(this, id, 0);
        unk_94C = id;
    }
}
