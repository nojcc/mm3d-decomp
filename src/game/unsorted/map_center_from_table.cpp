/* armcc 5.04 b82 matched TU. */
/* FUN_0050acfc (0x50ACFC): the map x at the middle of the bottom screen, from the map's own x. FUN_0050ad40
 * (0x50AD40): the map y at the middle of the bottom screen, from the map's own y. Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_0050acfc(void) {
    f32 result = D_006890F4.table->unk_14 / D_006890F4.unk_1C;
    result *= 160 - (320 - D_006890F4.unk_4C) / 2;
    result = D_006890F4.table->unk_1C + result;
    return result;
}

f32 FUN_0050ad40(void) {
    f32 result = D_006890F4.table->unk_14 / D_006890F4.unk_1C;
    result *= 120 - (240 - D_006890F4.unk_4E) / 2;
    result = D_006890F4.table->unk_20 + result;
    return result;
}
}
