/* armcc 5.04 b82 matched TU. */
/* FUN_001ee25c (0x1EE25C): sorts FUN_0017a7e8's byte (D_006B0840's byte 3) into three classes: 0 to 2 give 0, 3
 * and 4 give 1, 5 gives 2, anything else 0. FUN_00162550 (0x162550) tests the byte for 4. Its own unit, so FUN_0017a7e8
 * (src/game/unsorted/global_byte_loads.cpp) stays a call. Written from the game's code: no zeldaret counterpart. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

uint32_t FUN_0017a7e8(void); // 0x17A7E8

s32 FUN_001ee25c(void) {
    switch (FUN_0017a7e8()) {
        case 0:
        case 1:
        case 2:
            return 0;
        case 3:
        case 4:
            return 1;
        case 5:
            return 2;
    }
    return 0;
}

bool FUN_00162550(void) {
    return FUN_0017a7e8() == 4;
}
}
