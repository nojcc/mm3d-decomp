/* armcc 5.04 b82 matched TU. */
/* FUN_004f6ba0 (0x4F6BA0): moves the map's position by a distance on the screen, while the option is 1 and the map
 * is up. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004f6ba0(f32 x, f32 y, f32 dx, f32 dy) {
    if (gCommonData.unk_03523 == 1 && (D_006890F4.unk_10 & 4)) {
        f32 scale = D_006890F4.table->unk_14 / D_006890F4.unk_1C;

        y += dy * scale;
        x += dx * scale;
        D_006890F4.unk_2C = x;
        D_006890F4.unk_30 = y;
        FUN_00502948();
    }
}
}
