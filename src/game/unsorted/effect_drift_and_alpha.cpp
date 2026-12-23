/* armcc 5.04 b82 matched TU. */
/* FUN_004f2950 (0x4F2950): drifts an effect at random, with its alpha going up and down. Written from the game's code.
 */
#include "global.h"

typedef struct Unk4F2950 {
    /* 0x000 */ u32 unk_00[6];
    /* 0x018 */ Vec3f accel;
    /* 0x024 */ char unk_024[0x1C];
    /* 0x040 */ s16 unk_40;
    /* 0x042 */ s16 unk_42;
    /* 0x044 */ char unk_044[0xE];
    /* 0x052 */ s16 alpha;
    /* 0x054 */ s16 alphaStep;
} Unk4F2950;
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

void FUN_004f2950(PlayState* play, s32 index, Unk4F2950* self) {
    self->accel.x = Rand_ZeroOne() * 0.4f - 0.2f;
    self->accel.z = Rand_ZeroOne() * 0.4f - 0.2f;
    self->alpha += STEP_30FPS(self->alphaStep);
    if (self->alpha < 0) {
        self->alpha = 0;
        self->alphaStep = -self->alphaStep;
    } else if (self->alpha > 255) {
        self->alpha = 255;
        self->alphaStep = -self->alphaStep;
    }
    self->unk_42 += STEP_30FPS(self->unk_40);
}
}
