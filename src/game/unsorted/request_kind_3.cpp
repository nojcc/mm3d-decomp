/* armcc 5.04 b82 matched TU. */
/* FUN_00238ff8 (0x238FF8): sets up a request of kind 3. Written from the game's code. */
#include "global.h"

typedef struct Unk238FF8 {
    /* 0x00 */ char unk_0[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ char unk_A[0x2];
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ void* unk_10;
    /* 0x14 */ void* unk_14;
    /* 0x18 */ void* unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20;
} Unk238FF8;

extern "C" {

void FUN_00238ff8(Unk238FF8* self, u8 a, void* b, void* c, void* d, f32 value) {
    self->unk_20 = 3;
    self->unk_08 = D_006A0158.unk_8;
    self->unk_09 = a;
    self->unk_0C = b;
    self->unk_10 = b;
    self->unk_14 = c;
    self->unk_18 = d;
    self->unk_1C = value;
}
}
