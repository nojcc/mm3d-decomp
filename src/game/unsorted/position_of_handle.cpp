/* armcc 5.04 b82 matched TU. */
/* FUN_001b38e8 (0x1B38E8): the position FUN_001c677c gives for one of SeqPlayerMgr's handles, or 0. Written from
 * the game's code. */
#include "global.h"
#include "unk_1b38e8.h"
#include "sound/seq_player_mgr.h"

extern "C" {

s32 FUN_001b38e8(SeqPlayerMgr* self, s32 index) {
    Unk1B38E8Link link(&self->handles[index]);
    Unk1CDC6C info;

    if (link.GetInfo(&info)) {
        return info.unk_4;
    }
    return 0;
}
}
