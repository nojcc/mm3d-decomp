/* armcc 5.04 b82 matched TU. */
/* FUN_001ea718 (0x1EA718): tells the three sound managers to fade over a time, the sequences only when they are not
 * held; EnWarptag calls it where mm calls Audio_MuteAllSeqExceptSystemAndOcarina. Written from the game's code. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "unk_7cdb30.h"
#include "sound/seq_player_mgr.h"

extern "C" {

void FUN_001ea718(u16 duration) {
    if (!SeqPlayerMgr::Get().unk_905) {
        SeqPlayerMgr::Get().unk_900 = 1;
        SeqPlayerMgr::Get().FUN_001f581c(duration);
    }
    SfxStopMgr::Get().FUN_001c1e8c(duration * 4);
    Unk7CDB30::Get().FUN_00191db8(duration);
}
}
