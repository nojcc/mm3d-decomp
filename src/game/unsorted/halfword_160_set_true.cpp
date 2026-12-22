/* armcc 5.04 b82 matched TU. */
/* FUN_00146f04 (0x146F04): stores the halfword at +0x160 and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk146F04 {
    /* 0x000 */ char unk_000[0x160];
    /* 0x160 */ u16 unk_160;
} Unk146F04;

extern "C" {

s32 FUN_00146f04(Unk146F04* self, u16 value) {
    self->unk_160 = value;
    return true;
}
}
