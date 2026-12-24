/* armcc 5.04 b82 matched TU. */
/* FUN_00220270 (0x220270): the change frame of item change 13, as a float. Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_00220270(void) {
    return sPlayerItemChangeInfo[PLAYER_ITEM_CHG_13].changeFrame;
}
}
