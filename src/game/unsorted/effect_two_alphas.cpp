/* armcc 5.04 b82 matched TU. */
/* FUN_00476078 (0x476078): fades an effect's two alphas by its speeds, scaled to the frame rate. Written from the
 * game's code. */
#include "global.h"

struct Unk476078 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ s16 alpha;
    /* 0x42 */ char unk_42[0x8];
    /* 0x4A */ s16 alpha2;
    /* 0x4C */ char unk_4C[0x6];
    /* 0x52 */ s16 alphaSpeed;
    /* 0x54 */ s16 alpha2Speed;
    /* 0x56 */ u16 fadesIn;
};

static inline s32 ScaleStep(s16 value) {
    return value > 0 ? (s32)(value * 2.0f * (1.0f / 3.0f) + 0.5f) : (s32)(value * 2.0f * (1.0f / 3.0f) - 0.5f);
}

extern "C" {

void FUN_00476078(PlayState* play, u32 index, Unk476078* self) {
    s16 alpha = self->alpha;
    s16 alpha2;
    s16 step;

    alpha += ScaleStep(self->alphaSpeed);
    self->alpha = alpha;
    if (alpha < 0) {
        self->alpha = 0;
    }
    alpha2 = self->alpha2;
    step = self->alpha2Speed;
    if (self->fadesIn != 0) {
        alpha2 += ScaleStep(step);
        if (alpha2 > 255) {
            alpha2 = 255;
        }
    } else if (step > alpha2) {
        alpha2 = 0;
    } else {
        alpha2 -= ScaleStep(step);
    }
    self->alpha2 = alpha2;
}
}
