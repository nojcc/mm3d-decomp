/* armcc 5.04 b82 matched TU. */
/* FUN_004fd8a4 (0x4FD8A4): sets bit 0x02 of flag byte 3 of D_006890F4 when switch flag 37 is set, else clears it.
 * FUN_00507a8c (0x507A8C): clears bit 0x02 of the first flag byte of D_006890F4 when switch flag 0x7F is set, else
 * sets it. FUN_00507b2c (0x507B2C): sets bit 0x02 of flag byte 0x12 of D_006890F4 when switch flag 8 is set, else
 * clears it. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004fd8a4(PlayState* play) {
    if (Flags_GetSwitch(play, 37)) {
        D_006890F4.flags[0].unk_3 |= 2;
    } else {
        D_006890F4.flags[0].unk_3 &= ~2;
    }
}

void FUN_00507a8c(PlayState* play) {
    if (Flags_GetSwitch(play, 0x7F)) {
        D_006890F4.flags[0].unk_0 &= ~2;
    } else {
        D_006890F4.flags[0].unk_0 |= 2;
    }
}

void FUN_00507b2c(PlayState* play) {
    if (Flags_GetSwitch(play, 8)) {
        D_006890F4.flags[2].unk_2 |= 2;
    } else {
        D_006890F4.flags[2].unk_2 &= ~2;
    }
}
}
