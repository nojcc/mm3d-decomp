/* armcc 5.04 b82 matched TU. */
/* FUN_0012e09c (0x12E09C): stores its argument in the halfword at +0xA and clears the words at +0 and +4 and the
 * halfword at +8. Written from the game's code. */
#include "global.h"

typedef struct Unk12E09C {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u16 unk_8;
    /* 0xA */ u16 unk_A;
} Unk12E09C;

extern "C" {

void FUN_0012e09c(Unk12E09C* self, u16 value) {
    self->unk_A = value;
    self->unk_0 = 0;
    self->unk_4 = 0;
    self->unk_8 = 0;
}
}
