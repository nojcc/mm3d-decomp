/* armcc 5.04 b82 matched TU. */
/* FUN_001c20b8 (0x1C20B8): clears the words at +0, +4 and +8 and the byte at +0xC. Written from the game's code. */
#include "global.h"

typedef struct Unk1C20B8 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u8 unk_C;
} Unk1C20B8;

extern "C" {

void FUN_001c20b8(Unk1C20B8* self) {
    self->unk_0 = 0;
    self->unk_4 = 0;
    self->unk_8 = 0;
    self->unk_C = 0;
}
}
