/* armcc 5.04 b82 matched TU. */
/* FUN_001089fc (0x1089FC): clears the floats at +0x50 and +0x5C. Written from the game's code. */
#include "global.h"

typedef struct Unk1089FC {
    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ char unk_54[0x8];
    /* 0x5C */ f32 unk_5C;
} Unk1089FC;

extern "C" {

void FUN_001089fc(Unk1089FC* self) {
    self->unk_50 = 0.0f;
    self->unk_5C = 0.0f;
}
}
