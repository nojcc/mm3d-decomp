/* armcc 5.04 b82 matched TU. */
/* FUN_00165438 (0x165438): calls the starter's slot 2 with the handle, the id, 0 and the start information, and returns
 * what it returns. Written from the game's code. */
#include "global.h"
#include "unk_165438.h"

extern "C" {

Unk165438Result FUN_00165438(SeqPlayerMgrUnk3B4* player, SeqPlayerHandle* handle, s32 id, Unk165438Info* info) {
    return player->vfunc_08(handle, id, 0, info);
}
}
