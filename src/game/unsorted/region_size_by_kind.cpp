/* armcc 5.04 b82 matched TU. */
/* FUN_001299a4 (0x1299A4): gives the size of the memory region for a kind. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001299a4(s32 kind) {
    switch (kind) {
        case 0x20000:
            if (FUN_0013f384()) {
                return 0x180000;
            }
            return 0x300000;
        case 0x30000:
            if (FUN_0013f384()) {
                return 0x280000;
            }
            return 0x300000;
        default:
            return 0;
    }
}
}
