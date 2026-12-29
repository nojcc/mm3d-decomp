/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr_Dtor (0x1E1030): destroys its members. ~SeqPlayerHandle (0x130A2C), which it inlines for unk_4E0 and
 * gives to __aeabi_vec_dtor for its handles, lets go of the handle's sound. Written from the game's code. */
#include "global.h"
#include "sound/seq_player_mgr.h"

SeqPlayerHandle::~SeqPlayerHandle() {
    sound.FUN_00155014();
}

SeqPlayerMgr::~SeqPlayerMgr() {
}
