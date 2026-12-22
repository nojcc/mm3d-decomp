/* armcc 5.04 b82 matched TU. */
/* FUN_0060b5cc (0x60B5CC): stores the halfword count from +0 to +4 and the start through its second argument and
 * returns 0, or returns 0xE0E046C7 when there are more than 256. FUN_0060b650 (0x60B650): stores the halfword count
 * from +0 to +4 and the start through its second argument and returns 0, or returns 0xE0E046C8 when there are more
 * than 256. Written from the game's code. */
#include "global.h"

typedef struct Unk60B5CC {
    /* 0x0 */ u16* start;
    /* 0x4 */ u16* end;
} Unk60B5CC;

typedef struct Unk60B5CCOut {
    /* 0x0 */ u32 count;
    /* 0x4 */ u16* data;
} Unk60B5CCOut;

extern "C" {

u32 FUN_0060b5cc(Unk60B5CC* self, Unk60B5CCOut* out) {
    u32 count = self->end - self->start;

    if (count > 256) {
        return 0xE0E046C7;
    }
    out->count = count;
    out->data = self->start;
    return 0;
}

u32 FUN_0060b650(Unk60B5CC* self, Unk60B5CCOut* out) {
    u32 count = self->end - self->start;

    if (count > 256) {
        return 0xE0E046C8;
    }
    out->count = count;
    out->data = self->start;
    return 0;
}
}
