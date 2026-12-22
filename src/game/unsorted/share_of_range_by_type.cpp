/* armcc 5.04 b82 matched TU. */
/* FUN_0012e8dc (0x12E8DC): how far a value is through the range its type gives, from 0 to 1. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk12E8DC {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u16 unk_4;
    /* 0x6 */ u16 unk_6;
    /* 0x8 */ u16 unk_8;
    /* 0xA */ u16 unk_A;
    /* 0xC */ u8 type;
} Unk12E8DC;

extern "C" {

f32 FUN_0012e8dc(Unk12E8DC* self, s32 value) {
    f32 v = value;
    s32 range;

    switch (self->type) {
        case 0:
            range = (s16)(self->unk_6 - self->unk_0);
            break;
        case 1:
            range = (s16)(self->unk_8 - self->unk_2);
            break;
        case 2:
            range = 105;
            break;
    }
    if (value == 0) {
        return 0.0f;
    }
    if (range <= value) {
        return 1.0f;
    }
    return v / range;
}
}
