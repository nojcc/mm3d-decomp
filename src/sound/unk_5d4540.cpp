/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d4540 (0x5D4540): copies the word at +0xC to +0x14. Written from the game's code. */
#include "global.h"

struct Unk5D4540 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
};

extern "C" {

void FUN_005d4540(Unk5D4540* self) {
    self->unk_14 = self->unk_0C;
}
}
