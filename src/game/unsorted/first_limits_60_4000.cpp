/* armcc 5.04 b82 matched TU. */
/* FUN_001628b0 (0x1628B0): sets its counts and scales to their first values. Written from the game's code. */
#include "global.h"

typedef struct Unk1628B0 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ void* unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20;
} Unk1628B0;

extern "C" {

void FUN_001628b0(Unk1628B0* self) {
    self->unk_00 = 60;
    self->unk_04 = 4000;
    self->unk_08 = 100;
    self->unk_0C = 0.5f;
    self->unk_10 = 0.4f;
    self->unk_18 = 0.6f;
    self->unk_1C = 0.4f;
    self->unk_20 = 0;
    self->unk_14 = &D_006A406C;
}
}
