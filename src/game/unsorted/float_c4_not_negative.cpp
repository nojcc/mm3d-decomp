/* armcc 5.04 b82 matched TU. */
/* FUN_005d411c (0x5D411C): sets the float at +0xC4, not below 0. Written from the game's code. */
#include "global.h"

typedef struct Unk5D411C {
    /* 0x00 */ char unk_00[0xC4];
    /* 0xC4 */ f32 unk_C4;
} Unk5D411C;

extern "C" {

void FUN_005d411c(Unk5D411C* self, f32 value) {
    if (value < 0.0f) {
        value = 0.0f;
    }
    self->unk_C4 = value;
}
}
