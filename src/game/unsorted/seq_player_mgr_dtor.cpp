/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr_Dtor (0x1E1030): destroys its members. ~SeqPlayerHandle (0x130A2C), which it inlines for unk_4E0 and
 * gives to __aeabi_vec_dtor for its handles, lets go of the handle's sound. Unk7CDB30's destructor (0x1D5348), which
 * passes the same function for its 16 handles, is here too: compile.py places only one copy of a function.
 * Written from the game's code. */
#include "global.h"
#include "sound/seq_player_mgr.h"
#include "unk_7cdb30.h"
#include "z3Daudio.h"

SeqPlayerMgr::~SeqPlayerMgr() {
}

Unk7CDB30::~Unk7CDB30() {
}
