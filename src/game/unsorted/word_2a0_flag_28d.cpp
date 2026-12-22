/* armcc 5.04 b82 matched TU. */
/* FUN_005b5988 (0x5B5988): stores its fourth argument at +0x2A0 and sets the byte at +0x28D to 1. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5B5988 {
    /* 0x000 */ char unk_000[0x28D];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ char unk_28E[0x12];
    /* 0x2A0 */ u32 unk_2A0;
} Unk5B5988;

extern "C" {

void FUN_005b5988(Unk5B5988* self, u32 arg1, u32 arg2, u32 arg3) {
    self->unk_2A0 = arg3;
    self->unk_28D = true;
}
}
