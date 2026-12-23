/* armcc 5.04 b82 matched TU. */
/* FUN_001c24f0 (0x1C24F0): sets one of the floats at +0x48, not below 0, and their bit when it changes. FUN_001c252c
 * (0x1C252C): sets the float at +0x24, not below 0, and its bit when it changes. Written from the game's code. */
#include "global.h"

typedef struct Unk1C24F0 {
    /* 0x00 */ char unk_0[0x20];
    /* 0x20 */ u16 dirty;
    /* 0x22 */ char unk_22[0x2];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ char unk_28[0x20];
    /* 0x48 */ f32 unk_48[4];
} Unk1C24F0;

extern "C" {

void FUN_001c24f0(Unk1C24F0* self, s32 index, f32 value) {
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (self->unk_48[index] != value) {
        self->unk_48[index] = value;
        self->dirty |= 8;
    }
}

void FUN_001c252c(Unk1C24F0* self, f32 value) {
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (self->unk_24 != value) {
        self->unk_24 = value;
        self->dirty |= 0x40;
    }
}
}
