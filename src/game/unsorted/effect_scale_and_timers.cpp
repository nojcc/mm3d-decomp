/* armcc 5.04 b82 matched TU. */
/* FUN_004c9b2c (0x4C9B2C): steps an effect: its scale to zero and its two timers. Written from the game's code. */
#include "global.h"

typedef struct Unk4C9B2C {
    /* 0x000 */ u32 unk_00[6];
    /* 0x018 */ Vec3f velocity;
    /* 0x024 */ char unk_024[0x1C];
    /* 0x040 */ s16 unk_40;
    /* 0x042 */ s16 unk_42;
    /* 0x044 */ char unk_044[0x2];
    /* 0x046 */ s16 unk_46;
    /* 0x048 */ char unk_048[0x8];
    /* 0x050 */ s16 unk_50;
    /* 0x052 */ s16 unk_52;
    /* 0x054 */ s16 unk_54;
    /* 0x056 */ s16 unk_56;
} Unk4C9B2C;
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

void FUN_004c9b2c(PlayState* play, s32 index, Unk4C9B2C* self) {
    Math_StepToS(&self->unk_46, 0, self->unk_50);
    self->unk_52 += STEP_30FPS(self->unk_54);
    if (self->unk_54 > 0) {
        self->unk_54 -= STEP_30FPS(self->unk_56);
    }
    if (self->unk_54 < 0) {
        self->unk_54 = 0;
    }
}
}
