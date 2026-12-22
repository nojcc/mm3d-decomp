/* armcc 5.04 b82 matched TU. */
/* FUN_001122f0 (0x1122F0): copies two word pairs from its arguments to +0xC and +0x14 and clears its other fields.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1122F0Pair {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
} Unk1122F0Pair;

typedef struct Unk1122F0 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
} Unk1122F0;

extern "C" {

void FUN_001122f0(Unk1122F0* self, Unk1122F0Pair* a, Unk1122F0Pair* b) {
    self->unk_1D = 0;
    self->unk_0C = a->unk_0;
    self->unk_10 = a->unk_4;
    self->unk_14 = b->unk_0;
    self->unk_18 = b->unk_4;
    self->unk_1C = 0;
    self->unk_1E = 0;
    self->unk_08 = 0;
    self->unk_04 = 0;
}
}
