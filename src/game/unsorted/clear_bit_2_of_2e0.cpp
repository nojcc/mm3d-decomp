/* armcc 5.04 b82 matched TU. */
/* FUN_0011f4d4 (0x11F4D4): clears bit 0x02 of the byte at +0x2E0. Written from the game's code. */
#include "global.h"

typedef struct Unk11F4D4 {
    /* 0x0 */ char unk_0[0x2E0];
    /* 0x2E0 */ u8 unk_2E0;
} Unk11F4D4;

extern "C" {

void FUN_0011f4d4(Unk11F4D4* self) {
    self->unk_2E0 &= ~2;
}
}
