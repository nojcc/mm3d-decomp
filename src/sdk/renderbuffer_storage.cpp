/* RVCT 4.1 b1049 matched TU. */
/* FUN_00129154 (0x129154): allocates the bound renderbuffer's data in video memory, unless it has some of the same
 * format and size. Written from the game's code. */
#include "global.h"
#include "unk_136624.h"
#include "unk_6a3a94.h"
#include "z3Dgfx.h"

extern "C" {

void FUN_00129154(u32 target, u32 format, s32 width, s32 height) {
    u32 location = target & 0xFFFF0000;
    Unk136624* state = D_006A44E4;
    Unk149370* image;

    if (location == 0) {
        location = 0x20000; // video memory, bank A
    }
    switch (location) {
        case 0x20000: // video memory, bank A
        case 0x30000: // video memory, bank B
            break;
        default:
            return;
    }
    image = &D_006A3A94->boundRenderbuffer->image;
    if (image->data != NULL) {
        if (image->format == format && image->width == width && image->height == height) {
            return;
        }
        if (D_006A3DB4 != NULL) {
            D_006A3DB4(image->location, 0x103, image->name, image->data);
        }
        image->data = NULL;
    }
    FUN_0015af78(width, height, format, 0, 1, 0, image);
    image->data = D_006A3DB0 != NULL ? D_006A3DB0(location, 0x103, image->name, image->size) : NULL;
    image->location = location;
    state->flags |= 1;
}
}
