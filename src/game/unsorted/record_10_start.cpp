/* armcc 5.04 b82 matched TU. */
/* FUN_001c2074 (0x1C2074): sets up its fields: 0, 6.25f, 0 and the bytes 1, 0 and 0. Written from the game's code. */
#include "global.h"

typedef struct Unk1C2074 {
    /* 0x0 */ f32 unk_0;
    /* 0x4 */ f32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ u8 unk_C;
    /* 0xD */ u8 unk_D;
    /* 0xE */ u8 unk_E;
} Unk1C2074;

extern "C" {

void FUN_001c2074(void* obj) {
    Unk1C2074* self = (Unk1C2074*)obj;

    self->unk_0 = 0.0f;
    self->unk_4 = 6.25f;
    self->unk_8 = 0;
    self->unk_C = 1;
    self->unk_D = 0;
    self->unk_E = 0;
}
}
