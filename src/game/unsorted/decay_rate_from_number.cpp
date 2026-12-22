/* armcc 5.04 b82 matched TU. */
/* FUN_005d43b4 (0x5D43B4): sets the decay rate at +0xC from its number. FUN_005d4468 (0x5D4468): sets the decay rate
 * at +8 from its number. Written from the game's code. */
#include "global.h"

struct Unk5D43B4 {
    /* 0x0 */ char unk_00[8];
    /* 0x8 */ f32 unk_08;
    /* 0xC */ f32 unk_0C;
}; // size = 0x10

static inline f32 DecayRate(s32 n) {
    if (n == 127) {
        return 65535.0f;
    }
    if (n == 126) {
        return 24.0f;
    }
    if (n < 50) {
        return (n * 2 + 1) * (1.0f / 128.0f) * 0.2f;
    }
    return 60.0f / (126 - n) * 0.2f;
}

extern "C" {

void FUN_005d43b4(Unk5D43B4* self, s32 n) {
    self->unk_0C = DecayRate(n);
}

void FUN_005d4468(Unk5D43B4* self, s32 n) {
    self->unk_08 = DecayRate(n);
}
}
