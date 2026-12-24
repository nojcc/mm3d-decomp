/* armcc 5.04 b82 matched TU. */
/* FUN_0044c4d8, FUN_0044c51c and FUN_0044c560 (0x44C4D8, 0x44C51C, 0x44C560): run FUN_00448140, FUN_00492a50 and
 * FUN_0043b0a4, and keep the value at +0x60 at 5 or more for the kind 70. Written from the game's code. */
#include "global.h"

typedef struct Unk44C4D8B {
    /* 0x000 */ char unk_000[0x148];
    /* 0x148 */ u16 kind;
} Unk44C4D8B;

typedef struct Unk44C4D8 {
    /* 0x00 */ char unk_00[0x60];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ char unk_64[0x3C];
    /* 0xA0 */ Unk44C4D8B* unk_A0;
} Unk44C4D8;

extern "C" {

s32 FUN_0044c4d8(Unk44C4D8* self) {
    s32 ret = FUN_00448140(self);

    if (self->unk_A0->kind == 70) {
        self->unk_60 = (self->unk_60 > 5.0f) ? self->unk_60 : 5.0f;
    }
    return ret;
}

s32 FUN_0044c51c(Unk44C4D8* self) {
    s32 ret = FUN_00492a50(self);

    if (self->unk_A0->kind == 70) {
        self->unk_60 = (self->unk_60 > 5.0f) ? self->unk_60 : 5.0f;
    }
    return ret;
}

s32 FUN_0044c560(Unk44C4D8* self) {
    s32 ret = FUN_0043b0a4(self);

    if (self->unk_A0->kind == 70) {
        self->unk_60 = (self->unk_60 > 5.0f) ? self->unk_60 : 5.0f;
    }
    return ret;
}
}
