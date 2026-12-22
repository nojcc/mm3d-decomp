/* armcc 5.04 b82 matched TU. */
/* FUN_0037837c (0x37837C): sways for its timer, then plays the second animation. Written from the game's code. */
#include "global.h"

typedef void (*Unk37837CFunc)(Unk37837C* self, PlayState* play);

struct Unk37837C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11E8];
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0x16];
    /* 0x13FA */ s16 timer;
    /* 0x13FC */ char unk_13FC[0x28];
    /* 0x1424 */ Unk37837CFunc actionFunc;
}; // size = 0x1428

extern "C" {

void FUN_0037837c(Unk37837C* self, PlayState* play) {
    FUN_004cfab0(self->skelAnime);
    if (self->timer > 0) {
        self->timer--;
        self->actor.shape.rot.z = Math_SinS(self->timer * 0x333) * 1000.0f;
    } else {
        self->actionFunc = FUN_00411e94;
        self->timer = 9;
        FUN_0046bf8c(self->skelAnime, (struct AnimationHeader*)1, 1.0f, 0.0f,
                     FUN_00240c08(self->skelAnime, (struct AnimationHeader*)1), 2, 5.0f);
    }
}
}
