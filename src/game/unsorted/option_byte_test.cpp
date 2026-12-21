/* armcc 5.04 b82 matched TU. */
/* FUN_001b2558 (0x1B2558): tests the option byte at gCommonData+0x3523 against 3 (callers 0x2229BC and the screen at
 * 0x594570). FUN_001b2a54 (0x1B2A54) sets it, and the byte before it unless the value is 3, and clears
 * D_006890F4.unk_57 (the same callers and 0x59721C). Written from the game's code: no zeldaret counterpart. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" bool FUN_001b2558(void) {
    return gCommonData.unk_03523 != 3;
}

extern "C" void FUN_001b2a54(u8 value) {
    D_006890F4.unk_57 = 0;
    if (value != 3) {
        gCommonData.unk_03522 = value;
    }
    gCommonData.unk_03523 = value;
}
