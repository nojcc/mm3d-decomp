/* armcc 5.04 b82 matched TU. */
/* FUN_00164c48 (0x164C48): copies two colors, keeping the byte at +3 as it is: the other three in the same order when
 * it is asked to, else turned round. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00164c48(u32* dst, u8* src, s32 sameOrder) {
    s32 i;

    for (i = 0; i < 2; i++) {
        u32 color = *(u32*)&src[i * 4];
        u8 last = src[i * 4 + 3];

        dst[i] =
            sameOrder
                ? ((color & 0xFFFFFF) | (last << 24))
                : ((((color >> 24) | ((color >> 8) & 0xFF00) | ((color << 8) & 0xFF0000) | (color << 24)) & ~0xFF) |
                   last);
    }
}
}
