/* RVCT 4.1 b1049 matched TU. */
/* FUN_00154674 (0x154674): works out where the display's captured screens go in one buffer, the bottom one first, and
 * how many bytes it takes. It allows 3 bytes a pixel at most (0x1546B4, 0x15470C, 0x154770, 0x15478C), looks the top
 * screen's format up again for its second frame buffer (0x154738), and leaves room for 256 by 112 pixels more
 * (0x154794). 0x13F888 and 0x5D0414 fill in the formats and unk_04 first. Written from the game's code. */
#include "global.h"
#include "sdk/capture_buffer.h"

extern "C" {

static inline u32 Capture_BytesPerPixel(s32 format) {
    u32 size = 0;

    switch (format) {
        case 0:
            size = 4;
            break;
        case 1:
            size = 3;
            break;
        case 2:
        case 3:
        case 4:
            size = 2;
            break;
    }
    return size;
}

void FUN_00154674(Unk7B2890* info) {
    u32 bpp = Capture_BytesPerPixel(info->bottom.format);
    u32 size = CLAMP_MAX(bpp, 3) * (256 * 320);

    info->bottom.unk_0 = info->bottom.unk_4 = 0;
    bpp = Capture_BytesPerPixel(info->top.format);
    info->top.unk_0 = info->top.unk_4 = size;
    size += CLAMP_MAX(bpp, 3) * (256 * 400);
    if (info->unk_04) {
        bpp = Capture_BytesPerPixel(info->top.format);
        info->top.unk_4 = size;
        size += CLAMP_MAX(bpp, 3) * (256 * 400);
    }
    info->unk_00 = size + CLAMP_MAX(bpp, 3) * (256 * 112);
}
}
