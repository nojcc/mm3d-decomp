/* armcc 5.04 b82 matched TU. */
/* FUN_001952f4 (0x1952F4): sets the flag at +0x22C and, if asked, the float after it to 1 or 0. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1952F4 {
    /* 0x000 */ char unk_000[0x22C];
    /* 0x22C */ bool unk_22C;
    /* 0x230 */ f32 unk_230;
} Unk1952F4;

extern "C" {

void FUN_001952f4(Unk1952F4* self, bool on, bool now) {
    self->unk_22C = on;
    if (now) {
        self->unk_230 = on ? 1.0f : 0.0f;
    }
}
}
