/* armcc 5.04 b82 matched TU. */
/* FUN_001c4b40 (0x1C4B40): sets the flag at +0x11B and the float after it to 49 or 0, and clears the next one.
 * FUN_001d7440 (0x1D7440): sets the flag at +0x11B and the float after it to 30 or 0, and clears the next one.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1C4B40 {
    /* 0x000 */ char unk_000[0x11B];
    /* 0x11B */ bool unk_11B;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
} Unk1C4B40;

extern "C" {

void FUN_001c4b40(Unk1C4B40* self, bool on) {
    u32 frame = on ? 49 : 0;

    self->unk_11C = frame;
    self->unk_11B = on;
    self->unk_120 = 0.0f;
}

void FUN_001d7440(Unk1C4B40* self, bool on) {
    u32 frame = on ? 30 : 0;

    self->unk_11C = frame;
    self->unk_11B = on;
    self->unk_120 = 0.0f;
}
}
