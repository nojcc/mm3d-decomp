/* armcc 5.04 b82 matched TU. */
/* FUN_00140cc0 (0x140CC0): sets the word at +8 to 0x10000 and clears the rest. Written from the game's code. */
#include "global.h"

typedef struct Unk140CC0 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
} Unk140CC0;

extern "C" {

void FUN_00140cc0(Unk140CC0* self) {
    self->unk_0C = 0;
    self->unk_08 = 0x10000;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_15 = 0;
    self->unk_04 = 0;
    self->unk_00 = 0;
    self->unk_1C = 0;
    self->unk_18 = 0;
}
}
