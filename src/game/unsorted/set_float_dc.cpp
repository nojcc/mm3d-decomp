/* armcc 5.04 b82 matched TU. */
/* FUN_001313d0 (0x1313D0): sets a float of the array at +0xDC. Written from the game's code. */
#include "global.h"

struct Unk1313D0 {
    /* 0x00 */ char unk_00[0xDC];
    /* 0xDC */ f32 unk_DC[1]; // length not known
};

extern "C" {

void FUN_001313d0(Unk1313D0* self, s32 index, f32 value) {
    self->unk_DC[index] = value;
}
}
