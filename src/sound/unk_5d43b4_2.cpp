/* RVCT 4.1 b1049 matched TU. */
/* Unk5D43B4's setter for +0x18 (include/sound/track.h). The game has no copy of its own to place: armlink's --inline
 * put its one instruction in place of the calls. Its own unit, so that armcc does not inline it first. Written from the
 * game's code. */
#include "sound/track.h"

void Unk5D43B4::SetUnk18(u8 value) {
    unk_18 = value;
}
