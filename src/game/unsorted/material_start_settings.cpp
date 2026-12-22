/* armcc 5.04 b82 matched TU. */
/* FUN_005e94a8 (0x5E94A8): the settings a material starts with. Written from the game's code. */
#include "global.h"

struct Unk5E94A8 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
}; // size = 0x18

extern "C" {

void FUN_005e94a8(Unk5E94A8* self) {
    self->unk_00 = 0;
    self->unk_01 = 1;
    self->unk_02 = 1;
    self->unk_03 = 1;
    self->unk_04 = 0;
    self->unk_05 = 0;
    self->unk_06 = 0;
    self->unk_07 = 0;
    self->unk_08 = 0.0f;
    self->unk_0C = 0;
    self->unk_10 = 0.0f;
    self->unk_14 = 0x405;
    self->unk_16 = 0x901;
}
}
