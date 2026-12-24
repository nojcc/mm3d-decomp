/* armcc 5.04 b82 matched TU. */
/* FUN_0013f39c (0x13F39C): sets the byte at D_006A3E14 and, when its argument is set, calls FUN_0012fe90. Written from
 * the game's code. */
#include "global.h"
#include "sdk/applet.h"
#include "unk_6a3e14.h"

extern "C" {

void FUN_0012fe90(void); // 0x12FE90

void FUN_0013f39c(s32 value) {
    D_006A3E14.unk_00 = 1;
    if (value != 0) {
        FUN_0012fe90();
    }
}
}
