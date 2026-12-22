/* armcc 5.04 b82 matched TU. */
/* FUN_0043a8f0 (0x43A8F0): whether the words at +4 and +8 are equal. Written from the game's code. */
#include "global.h"

typedef struct Unk43A8F0 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk43A8F0;

extern "C" {

bool FUN_0043a8f0(Unk43A8F0* self) {
    return self->unk_8 == self->unk_4;
}
}
