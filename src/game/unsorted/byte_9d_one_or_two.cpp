/* armcc 5.04 b82 matched TU. */
/* FUN_00135ff8 (0x135FF8): whether the byte at +0x9D of a sound player is 1 or 2. SeqPlayerMgr::FUN_00191a18 calls it
 * twice, and takes the player as void* (include/z3Daudio.h). Written from the game's code: no zeldaret counterpart. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "sound/player.h"

extern "C" {

bool FUN_00135ff8(Unk193F34* sound) {
    return sound->unk_9D == 1 || sound->unk_9D == 2;
}
}
