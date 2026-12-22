/* armcc 5.04 b82 matched TU. */
/* FUN_004f6b18 (0x4F6B18): where a point of the map is on the screen, at one of two zooms. FUN_0050ac74 (0x50AC74):
 * the map x at the middle of the bottom screen, for the map's width. FUN_0050acb8 (0x50ACB8): the map y at the
 * middle of the bottom screen, for the map's height. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004f6b18(f32* outX, f32* outY, s32 second, f32 x, f32 y) {
    f32 zoom = second ? D_006890F4.unk_24 : D_006890F4.unk_20;
    if (zoom != 0.0f) {
        f32 scale = D_006890F4.table->unk_10 * zoom;
        f32 dx = (x - D_006890F4.unk_2C) * scale;
        f32 dy = (y - D_006890F4.unk_30) * scale;
        s32 offset = second ? 0 : D_006890F4.unk_5E;
        *outX = dx + 160.0f;
        *outY = dy + 120.0f + offset;
    }
}

f32 FUN_0050ac74(void) {
    f32 result = D_006890F4.table->unk_14 / D_006890F4.unk_1C;
    result *= 160 - (320 - D_006890F4.unk_4C) / 2;
    result = D_006890F4.table->unk_24 - result;
    return result;
}

f32 FUN_0050acb8(void) {
    f32 result = D_006890F4.table->unk_14 / D_006890F4.unk_1C;
    result *= 120 - (240 - D_006890F4.unk_4E) / 2;
    result = D_006890F4.table->unk_28 - result;
    return result;
}
}
