/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr::FUN_00179578 (0x179578): starts sound arg on the handle at +0x4CC unless one is kept at +0x968, and
 * returns whether it started. Written from the game's code. */
#include "z3Daudio.h"
#include "unk_165438.h"
#include "sound/seq_player_mgr.h"

bool SeqPlayerMgr::FUN_00179578(s32 arg) {
    if (unk_968 != -1) {
        return false;
    }
    unk_968 = arg;

    Unk165438Info info;
    info.unk_00 = 2;
    info.unk_0C = unk_4E8;
    return FUN_00165438(&unk_3B4, &handles[0], arg, &info).unk_0 == 0;
}
