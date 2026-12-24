/* armcc 5.04 b82 matched TU. */
/* FUN_0013e910 (0x13E910): clears the state but its five words at +0x4C, sets the size to 160 by 120 and calls
 * FUN_0013e958. Written from the game's code. */
#include "global.h"

typedef struct Unk13E910Block {
    /* 0x00 */ u32 unk_00[5];
} Unk13E910Block;

typedef struct Unk13E910 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ char unk_08[8];
    /* 0x10 */ s32 width;
    /* 0x14 */ s32 height;
    /* 0x18 */ char unk_18[0x34];
    /* 0x4C */ Unk13E910Block unk_4C;
    /* 0x60 */ char unk_60[0x23];
    /* 0x83 */ u8 unk_83;
    /* 0x84 */ char unk_84[0x7C];
} Unk13E910;

extern "C" {

void FUN_0013e910(Unk13E910* self) {
    Unk13E910Block saved = self->unk_4C;

    memset(self->unk_08, 0, 0xF8);
    self->width = 160;
    self->height = 120;
    self->unk_83 = 3;
    self->unk_4C = saved;
    FUN_0013e958(self->unk_00);
}
}
