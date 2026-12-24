/* RVCT 4.1 b1049 matched TU. */
/* FUN_0012f814 (0x12F814): answers a sleep query: sets the byte FUN_0013f448 keeps, and replies unless the answer is
 * put off. FUN_0013f3c4 (0x13F3C4): clears the flag at 0x6A3E14, and answers with 0 when its argument is set. No assert
 * string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/applet.h"
#include "unk_6a3e14.h"

static inline void ReplySleepQuery(s32 reply) {
    switch (reply) {
        case 0:
            FUN_0013f448(3);
            break;
        case 1:
            FUN_0013f448(2);
            break;
        case 2:
            FUN_0013f448(1);
            return;
        default:
            return;
    }
    APT_ReplySleepQuery_Locked(reply);
}

extern "C" {

void FUN_0012f814(s32 reply) {
    ReplySleepQuery(reply);
}

void FUN_0013f3c4(s32 value) {
    D_006A3E14.unk_00 = false;
    if (value) {
        ReplySleepQuery(0);
    }
}
}
