/* armcc 5.04 b82 matched TU. */
/* FUN_00610cf8 (0x610CF8): whether the object at +0x1A8 exists and its word at +0xC differs from the word at +0x1D8.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk610CF8Sub {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk610CF8Sub;

typedef struct Unk610CF8 {
    /* 0x0 */ char unk_0[0x1A8];
    /* 0x1A8 */ Unk610CF8Sub* unk_1A8;
    /* 0x1AC */ char unk_1AC[0x2C];
    /* 0x1D8 */ u32 unk_1D8;
} Unk610CF8;

extern "C" {

bool FUN_00610cf8(Unk610CF8* self) {
    if (self->unk_1A8 != NULL && self->unk_1A8->unk_C != self->unk_1D8) {
        return true;
    }
    return false;
}
}
