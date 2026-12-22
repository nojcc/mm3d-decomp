/* armcc 5.04 b82 matched TU. */
/* FUN_004ec774 (0x4EC774): clears bit 0x02 of flag byte 8 of D_006890F4 when switch flag 10 is set, else sets bit 0x02
 * of flag byte 0. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004ec774(PlayState* play) {
    if (Flags_GetSwitch(play, 10)) {
        D_006890F4.flags[1].unk_0 &= ~2;
    } else {
        D_006890F4.flags[0].unk_0 |= 2;
    }
}
}
