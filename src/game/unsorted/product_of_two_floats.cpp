/* armcc 5.04 b82 matched TU. */
/* FUN_00517210 (0x517210): sets the float at +0x5C to the product of those at +0x4C and +0x60. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk517210 {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ char unk_50[0xC];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
} Unk517210;

extern "C" {

void FUN_00517210(Unk517210* self) {
    self->unk_5C = self->unk_4C * self->unk_60;
}
}
