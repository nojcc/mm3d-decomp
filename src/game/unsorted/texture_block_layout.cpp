/* armcc 5.04 b82 matched TU. */
/* FUN_001b8b3c (0x1B8B3C): keeps an area's size and two textures' block sizes, with the larger of each and how many
 * blocks fit. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_1b8b3c.h"

extern "C" {

void FUN_001b8b3c(Unk1B8B3C* out, s32 width, s32 height, s32 down1, s32 across1, s32 down2, s32 across2) {
    out->width = width;
    out->height = height;
    out->unk_0C = down1;
    out->unk_10 = across1;
    out->unk_14 = down2;
    out->unk_18 = across2;
    out->unk_1C = down1 > down2 ? down1 : down2;
    out->unk_20 = across1 > across2 ? across1 : across2;
    out->unk_3C = (width / out->unk_1C) * (height / out->unk_20);
    out->unk_34 = (out->unk_1C * out->unk_20) / (down1 * across1);
    out->unk_38 = (out->unk_1C * out->unk_20) / (down2 * across2);
    out->unk_24 = -1;
    out->unk_28 = -1;
    out->unk_2C = 0;
    out->unk_30 = 0;
}
}
