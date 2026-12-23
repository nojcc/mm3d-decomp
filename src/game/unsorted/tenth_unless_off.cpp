/* armcc 5.04 b82 matched TU. */
/* FUN_001c6744 (0x1C6744): returns 0 while it is off and the float at +0x10 is 0, else a tenth of the one at +4.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1C6744 {
    /* 0x00 */ u8 unk_0;
    /* 0x01 */ char unk_1[0x3];
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ char unk_8[0x8];
    /* 0x10 */ f32 unk_10;
} Unk1C6744;

extern "C" {

f32 FUN_001c6744(Unk1C6744* self) {
    if (self->unk_0 == 0 && self->unk_10 == 0.0f) {
        return 0.0f;
    }
    return self->unk_4 * 0.1f;
}
}
