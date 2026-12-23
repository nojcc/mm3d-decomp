/* armcc 5.04 b82 matched TU. */
/* FUN_0046b7ec (0x46B7EC): starts a fade: from 0 to 1, or from 1 to 0. Written from the game's code. */
#include "global.h"

typedef struct Unk46B7EC {
    /* 0x00 */ char unk_0[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
} Unk46B7EC;

extern "C" {

void FUN_0046b7ec(Unk46B7EC* self) {
    self->unk_08 = 0.1f;
    if (self->unk_14 == 0) {
        self->unk_0C = 1.0f;
        self->unk_10 = 0.0f;
    } else {
        self->unk_0C = 0.0f;
        self->unk_10 = 1.0f;
    }
    CopyF32(&self->unk_04, &self->unk_0C);
}
}
