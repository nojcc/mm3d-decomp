/* armcc 5.04 b82 matched TU. */
/* FUN_001c2310 (0x1C2310): sets a value one higher than its argument, not under 0, and marks it as changed. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk1C2310 {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u16 flags;
    /* 0x22 */ char unk_22[0x22];
    /* 0x44 */ f32 unk_44;
} Unk1C2310;

extern "C" {

void FUN_001c2310(Unk1C2310* self, f32 value) {
    value = value + 1.0f;
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (self->unk_44 != value) {
        self->unk_44 = value;
        self->flags |= 8;
    }
}
}
