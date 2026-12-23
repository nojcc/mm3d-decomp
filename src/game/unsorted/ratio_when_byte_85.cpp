/* armcc 5.04 b82 matched TU. */
/* FUN_00610ab0 (0x610AB0): returns the ratio of the floats at +0x40 and +0x38 while the byte at +0x85 is set, else 1.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk610AB0 {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ char unk_3C[0x4];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ char unk_44[0x41];
    /* 0x85 */ u8 unk_85;
} Unk610AB0;

extern "C" {

f32 FUN_00610ab0(Unk610AB0* self) {
    f32 ratio = 1.0f;

    if (self->unk_85) {
        ratio = self->unk_40 / self->unk_38;
    }
    return ratio;
}
}
