/* armcc 5.04 b82 matched TU. */
/* FUN_0012e8d4 (0x12E8D4): FUN_0012e8dc, the next function, on the range at +0x2C. Written from the game's code. */
#include "unk_12e8dc.h"

struct Unk12E8D4 {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ Unk12E8DC unk_2C;
};

extern "C" {

f32 FUN_0012e8d4(Unk12E8D4* self, s32 value) {
    return FUN_0012e8dc(&self->unk_2C, value);
}
}
