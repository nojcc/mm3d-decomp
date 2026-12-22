/* armcc 5.04 b82 matched TU. */
/* FUN_005b52d0 (0x5B52D0): whether the map flag word in its second argument is shown: type 5 always, type 4 while its
 * switch flag is clear. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_005b52d0(PlayState* play, u32 flags) {
    u32 type = (flags << 22) >> 29;

    if (type == 5) {
        return true;
    }
    if (type == 4 && !Flags_GetSwitch(play, flags & 0x7F)) {
        return true;
    }
    return false;
}
}
