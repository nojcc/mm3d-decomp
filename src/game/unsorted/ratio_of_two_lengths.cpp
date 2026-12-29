/* armcc 5.04 b82 matched TU. */
/* FUN_001272c4 (0x1272C4): returns a size's ratio, height over width, with the two of them. Written from the game's
 * code. */
#include "global.h"
#include "unk_6b35b0.h"

extern "C" {

Unk1272C4Ratio FUN_001272c4(Unk12308C* self) {
    Unk1272C4Ratio out;

    out.height = self->height;
    out.width = self->width;
    out.ratio = out.height / out.width;
    return out;
}
}
