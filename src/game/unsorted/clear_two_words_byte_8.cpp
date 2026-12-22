/* armcc 5.04 b82 matched TU. */
/* FUN_001c20a4 (0x1C20A4): clears the words at +0 and +4 and the byte at +8. Written from the game's code. */
#include "global.h"

typedef struct Unk1C20A4 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u8 unk_8;
} Unk1C20A4;

extern "C" {

void FUN_001c20a4(Unk1C20A4* self) {
    self->unk_0 = 0;
    self->unk_4 = 0;
    self->unk_8 = 0;
}
}
