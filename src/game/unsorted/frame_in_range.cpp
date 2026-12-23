/* armcc 5.04 b82 matched TU. */
/* FUN_001d93d0 (0x1D93D0): whether a frame is in the range, which may wrap around the end. Written from the game's
 * code. */
#include "global.h"

struct Unk1D93D0Range {
    s32 start;
    s32 end;
    s32 count;
};
struct Unk1D93D0 {
    s32 unk_0;
    s32 length;
    Unk1D93D0Range* range;
};

extern "C" {

s32 FUN_001d93d0(Unk1D93D0* self, s32 frame) {
    Unk1D93D0Range* range = self->range;

    if (range->count > 0) {
        s32 start = range->start;
        s32 end = range->end;

        if (end > start) {
            if (start <= frame && frame < end) {
                return true;
            }
        } else {
            if (frame >= 0 && end > frame) {
                return true;
            }
            if (start <= frame && frame < self->length) {
                return true;
            }
        }
    }
    return false;
}
}
