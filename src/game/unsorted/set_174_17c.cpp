/* FUN_001bafe4 (0x1BAFE4) and FUN_001baffc (0x1BAFFC): store two floats in the first and third words of one of two
 * three-float members (+0x174 and +0x168) of an object whose class has no header, and the first in the second word
 * too when the second float is 1 or more (Cutscene_ProcessCommands and 0x4ECCB8 call both). Written from the game's
 * code: no zeldaret counterpart. */
#include "global.h"

struct Unk1BAFE4Value {
    /* 0x0 */ f32 unk_0;
    /* 0x4 */ f32 unk_4;
    /* 0x8 */ f32 unk_8;
}; // size = 0xC

struct Unk1BAFE4 {
    /* 0x000 */ char unk_000[0x168];
    /* 0x168 */ Unk1BAFE4Value unk_168;
    /* 0x174 */ Unk1BAFE4Value unk_174;
};

extern "C" void FUN_001bafe4(Unk1BAFE4* self, f32 a, f32 b) {
    self->unk_174.unk_8 = b;
    self->unk_174.unk_0 = a;
    if (b >= 1.0f) {
        self->unk_174.unk_4 = a;
    }
}

extern "C" void FUN_001baffc(Unk1BAFE4* self, f32 a, f32 b) {
    self->unk_168.unk_8 = b;
    self->unk_168.unk_0 = a;
    if (b >= 1.0f) {
        self->unk_168.unk_4 = a;
    }
}
