/* armcc 5.04 b82 matched TU. */
/* FUN_005dae28 (0x5DAE28): sets a record up with FUN_001c2074, then the fields after it. Written from the game's code.
 */
#include "global.h"

typedef struct Unk5DAE28 {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
} Unk5DAE28;

extern "C" {

Unk5DAE28* FUN_005dae28(Unk5DAE28* self) {
    FUN_001c2074(self);
    self->unk_10 = 0;
    self->unk_14 = 0.0f;
    self->unk_18 = 1.0f;
    self->unk_1C = 0;
    self->unk_1D = 0;
    return self;
}
}
