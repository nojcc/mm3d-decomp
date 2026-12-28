/* armcc 5.04 b82 matched TU. */
/* FUN_003db5c4 (0x3DB5C4): calls Audio_PlaySfx_AtPos; callers pass a position and a sound id. mm's
 * Lib_PlaySfx_AtPos is a candidate. Its own unit, as none of the callers inline it. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_003db5c4(Vec3f* pos, u32 sfxId) {
    Audio_PlaySfx_AtPos(pos, sfxId);
}
}
