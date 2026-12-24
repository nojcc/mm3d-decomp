/* armcc 5.04 b82 matched TU. */
/* FUN_004ec7ac (0x4EC7AC): stores its second argument at +0x2C of D_007B1558 for 0x20000 or at +0x58 for 0x30000.
 * Written from the game's code. */
#include "global.h"
#include "unk_7b1558.h"

extern "C" {

void FUN_004ec7ac(s32 id, u32 value) {
    if (id == 0x20000) {
        D_007B1558.unk_04.unk_28 = value;
    } else if (id == 0x30000) {
        D_007B1558.unk_30.unk_28 = value;
    }
}
}
