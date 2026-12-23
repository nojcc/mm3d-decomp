/* armcc 5.04 b82 matched TU. */
/* FUN_005d12d8 (0x5D12D8): clears the three words at +0x18, sets the float after them to 0.5f and the bytes to 1 and 0.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk5D12D8 {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
} Unk5D12D8;

extern "C" {

void FUN_005d12d8(Unk5D12D8* self) {
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
    self->unk_24 = 0.5f;
    self->unk_28 = 1;
    self->unk_29 = 0;
}
}
