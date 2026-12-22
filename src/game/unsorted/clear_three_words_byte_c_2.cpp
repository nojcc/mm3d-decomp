/* armcc 5.04 b82 matched TU. */
/* FUN_005c72f8 (0x5C72F8): clears the words at +0, +4 and +8 and the byte at +0xC. Written from the game's code. */
#include "global.h"

typedef struct Unk5C72F8 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u8 unk_C;
} Unk5C72F8;

extern "C" {

void FUN_005c72f8(Unk5C72F8* self) {
    self->unk_0 = 0;
    self->unk_4 = 0;
    self->unk_8 = 0;
    self->unk_C = 0;
}
}
