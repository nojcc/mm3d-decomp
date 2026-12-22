/* armcc 5.04 b82 matched TU. */
/* FUN_0011be28 (0x11BE28): switches between the screens 0x700, 0x701 and 0x702, with their widths 400, 800 and 400.
 * Written from the game's code. */
#include "global.h"
#include "unk_7b2700.h"

extern "C" {

void FUN_0011be28(u32 mode) {
    if (D_007B2700.mode == mode) {
        return;
    }
    switch (mode) {
        case 0x700:
            D_007B2700.width = 400;
            break;
        case 0x701:
            D_007B2700.width = 800;
            break;
        case 0x702:
            D_007B2700.width = 400;
            break;
        default:
            return;
    }
    D_007B2700.mode = mode;
}
}
