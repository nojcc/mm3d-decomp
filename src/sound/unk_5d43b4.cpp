/* RVCT 4.1 b1049 matched TU. */
/* A channel's envelope (Unk5D43B4 in include/sound/track.h):
 *   FUN_005d436c (0x5D436C)   sets it up
 *   FUN_005d43b4 (0x5D43B4)   sets the rate at +0xC from its number
 *   FUN_005d442c (0x5D442C)   starts it from ten times its argument
 *   FUN_005d4448 (0x5D4448)   stores (n + 1) squared, divided by 4
 *   FUN_005d4468 (0x5D4468)   sets the rate at +8 from its number
 *   FUN_005d44e0 (0x5D44E0)   sets the word at +0x10 to word N of the table at 0x6395DC
 *   FUN_005d44f4 (0x5D44F4)   sets it up from the constant at 0x6394D8, and returns it
 * Written from the game's code. */
#include "sound/track.h"

extern "C" {

extern u32 D_006395DC[];
extern const f32 D_006394D8;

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

void FUN_005d43b4(Unk5D43B4* self, s32 n) {
    self->unk_0C = DecayRate(n);
}

void FUN_005d442c(Unk5D43B4* self, f32 value) {
    self->unk_00 = 0;
    self->unk_04 = value * 10.0f;
}

void FUN_005d4448(Unk5D43B4* self, s32 n) {
    n++;
    self->unk_14 = (n * n) / 4;
}

void FUN_005d4468(Unk5D43B4* self, s32 n) {
    self->unk_08 = DecayRate(n);
}

void FUN_005d44e0(Unk5D43B4* self, s32 index) {
    self->unk_10 = D_006395DC[index];
}

void FUN_005d436c(Unk5D43B4* self, f32 value) {
    FUN_005d44e0(self, 127);
    FUN_005d4448(self, 0);
    FUN_005d4468(self, 127);
    self->unk_18 = 127;
    FUN_005d43b4(self, 127);
    FUN_005d442c(self, value);
}

Unk5D43B4* FUN_005d44f4(Unk5D43B4* self) {
    FUN_005d436c(self, D_006394D8);
    return self;
}
}
