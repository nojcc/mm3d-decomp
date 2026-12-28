/* armcc 5.04 b82 matched TU. */
/* FUN_0051104c (0x51104C): moves the map's position, clamped as at the zoom unk_24, and keeps the result at +0x34.
 * FUN_00502948 (0x502948), which it calls, is in the same file: the game holds the old zoom in s4 across the call.
 * Written from the game's code. */
#include "global.h"

extern "C" {

// FUN_00502948: keeps the position inside the table's bounds, less a margin of half unk_4C (unk_4E) times the
// scale. 14 words off: in the x half the game loads the table's low bound after the multiply and holds the low
// bound in s0, armcc in s1.
#ifdef NON_MATCHING
void FUN_00502948(void) {
    f32 scale = D_006890F4.table->unk_14 / D_006890F4.unk_1C;
    f32 marginX;
    f32 minX;
    f32 maxX;
    f32 marginY;
    f32 minY;
    f32 maxY;
    f32 temp;

    marginX = (160 - (320 - D_006890F4.unk_4C) / 2) * scale;
    minX = D_006890F4.table->unk_1C + marginX;
    maxX = D_006890F4.table->unk_24 - marginX;
    if (minX > maxX) {
        temp = minX;
        minX = maxX;
        maxX = temp;
    }
    if (D_006890F4.unk_2C < minX) {
        D_006890F4.unk_2C = minX;
    } else {
        D_006890F4.unk_2C = CLAMP_MAX(D_006890F4.unk_2C, maxX);
    }

    marginY = (120 - (240 - D_006890F4.unk_4E) / 2) * scale;
    minY = D_006890F4.table->unk_20 + marginY;
    maxY = D_006890F4.table->unk_28 - marginY;
    if (minY > maxY) {
        temp = minY;
        minY = maxY;
        maxY = temp;
    }
    if (D_006890F4.unk_30 < minY) {
        D_006890F4.unk_30 = minY;
    } else {
        D_006890F4.unk_30 = CLAMP_MAX(D_006890F4.unk_30, maxY);
    }
}
#endif

void FUN_0051104c(f32 x, f32 y) {
    D_006890F4.unk_2C = x;
    D_006890F4.unk_30 = y;

    f32 prev = D_006890F4.unk_1C;

    D_006890F4.unk_1C = D_006890F4.unk_24;
    FUN_00502948();
    D_006890F4.unk_34 = D_006890F4.unk_2C;
    D_006890F4.unk_38 = D_006890F4.unk_30;
    D_006890F4.unk_1C = prev;
}
}
