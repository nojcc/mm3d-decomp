/* armcc 5.04 b82 matched TU. */
/* FUN_00163420 (0x163420): sets up its fields: 250, 0.4f, 0.5f and 0. Written from the game's code. */
#include "global.h"

typedef struct Unk163420 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ f32 unk_4;
    /* 0x8 */ f32 unk_8;
    /* 0xC */ u8 unk_C;
} Unk163420;

extern "C" {

Unk163420* FUN_00163420(Unk163420* self) {
    self->unk_0 = 250;
    self->unk_4 = 0.4f;
    self->unk_8 = 0.5f;
    self->unk_C = 0;
    return self;
}
}
