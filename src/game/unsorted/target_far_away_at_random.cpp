/* armcc 5.04 b82 matched TU. */
/* FUN_0044a760 (0x44A760): puts the actor's target far away in a random direction. Written from the game's code. */
#include "global.h"

struct Unk44A760 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x78];
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ char unk_274[4];
    /* 0x278 */ f32 unk_278;
}; // size = 0x27C

extern "C" {

void FUN_0044a760(Unk44A760* self, PlayState* play) {
    f32 dist = 6000.0f;
    if (play->unk_F0E0 == &self->actor) {
        dist = 6000.0f * 0.6f;
    }
    s16 yaw = Rand_ZeroFloat(65536.0f);
    self->unk_270 = Math_SinS(yaw) * dist * play->sGiantModeScaleFactor;
    self->unk_278 = Math_CosS(yaw) * dist * play->sGiantModeScaleFactor;
}
}
