/* armcc 5.04 b82 matched TU. */
/* FUN_005dadfc (0x5DADFC): clears its fields from +0x10 on, but for 1.0f at +0x18. Written from the game's code. */
#include "global.h"

typedef struct Unk5DADFC {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
} Unk5DADFC;

extern "C" {

void FUN_005dadfc(Unk5DADFC* self) {
    self->unk_14 = 0.0f;
    self->unk_18 = 1.0f;
    self->unk_10 = 0;
    self->unk_1C = 0;
    self->unk_1D = 0;
}
}
