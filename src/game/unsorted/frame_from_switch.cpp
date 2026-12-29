/* armcc 5.04 b82 matched TU. */
/* FUN_001c4b40 (0x1C4B40): sets the flag at +0x11B and the float after it to 49 or 0, and clears the next one.
 * FUN_001d7440 (0x1D7440): sets the flag at +0x11B and the float after it to 30 or 0, and clears the next one.
 * Written from the game's code. */
#include "global.h"
#include "z3Dlayout.h"

extern "C" {

void FUN_001c4b40(TextElement* self, s8 on) {
    u32 frame = on ? 49 : 0;

    self->style.unk_F4 = frame;
    self->style.unk_F3 = on;
    self->style.unk_F8 = 0.0f;
}

void FUN_001d7440(TextElement* self, bool on) {
    u32 frame = on ? 30 : 0;

    self->style.unk_F4 = frame;
    self->style.unk_F3 = on;
    self->style.unk_F8 = 0.0f;
}
}
