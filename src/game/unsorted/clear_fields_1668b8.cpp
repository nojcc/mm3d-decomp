/* armcc 5.04 b82 matched TU. */
/* FUN_001668b8 (0x1668B8): clears its words at +0xC, +0x58, +0x5C, +0 and +4, its bytes at +0x14 to +0x17 and its
 * halfword at +0x20. Written from the game's code. */
#include "global.h"

typedef struct Unk1668B8 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ char unk_22[0x36];
    /* 0x58 */ u32 unk_58;
    /* 0x5C */ u32 unk_5C;
} Unk1668B8;

extern "C" {

void FUN_001668b8(Unk1668B8* self) {
    self->unk_0C = 0;
    self->unk_14 = 0;
    self->unk_15 = 0;
    self->unk_16 = 0;
    self->unk_17 = 0;
    self->unk_20 = 0;
    self->unk_58 = 0;
    self->unk_5C = 0;
    self->unk_00 = 0;
    self->unk_04 = 0;
}
}
