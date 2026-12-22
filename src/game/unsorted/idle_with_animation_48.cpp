/* armcc 5.04 b82 matched TU. */
/* FUN_003e8714 (0x3E8714): has the actor idle for a random time. Written from the game's code. */
#include "global.h"

typedef void (*Unk3E8714Func)(Unk3E8714* self, PlayState* play);

struct Unk3E8714 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ Unk3E8714Func actionFunc;
    /* 0x01FC */ char unk_01FC[0xC];
    /* 0x0208 */ s16 timer;
    /* 0x020A */ char unk_020A[0x3E];
    /* 0x0248 */ SkelAnime skelAnime;
    /* 0x02D4 */ char unk_02D4[0x5538];
    /* 0x580C */ f32 unk_580C;
}; // size = 0x5810

extern "C" {

void FUN_003e8714(Unk3E8714* self) {
    self->actionFunc = FUN_002c5c54;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)48, -20.0f);
    self->timer = (Rand_ZeroFloat(60.0f) + 40.0f) * 3.0f * 0.5f;
    self->unk_580C = 1.0f;
}
}
