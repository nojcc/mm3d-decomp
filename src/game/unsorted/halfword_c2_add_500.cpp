/* armcc 5.04 b82 matched TU. */
/* FUN_003b5358 (0x3B5358): adds 500 to the halfword at +0xC2. Written from the game's code. */
#include "global.h"

typedef struct Unk3B5358 {
    /* 0x00 */ char unk_00[0xC2];
    /* 0xC2 */ s16 unk_C2;
} Unk3B5358;

extern "C" {

void FUN_003b5358(Unk3B5358* self) {
    self->unk_C2 += 500;
}
}
