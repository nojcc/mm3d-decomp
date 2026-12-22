/* armcc 5.04 b82 matched TU. */
/* FUN_005d5e84 (0x5D5E84): clears the three words at +0 and the byte at +0xC when that byte is set. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5D5E84 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u8 unk_C;
} Unk5D5E84;

extern "C" {

void FUN_005d5e84(Unk5D5E84* self) {
    if (self->unk_C) {
        self->unk_0 = 0;
        self->unk_4 = 0;
        self->unk_8 = 0;
        self->unk_C = false;
    }
}
}
