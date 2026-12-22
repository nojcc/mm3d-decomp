/* armcc 5.04 b82 matched TU. */
/* FUN_00411e94 (0x411E94): repeats the actor's animation while its timer runs, then plays the third and starts to sway.
 * Written from the game's code. */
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

void FUN_00411e94(Unk37837C* self, PlayState* play) {
    if (SkelAnime_Update(self->skelAnime)) {
        if (self->timer > 0) {
            self->timer--;
            FUN_0046bf8c(self->skelAnime, self->skelAnime->animation, 1.0f, 0.0f,
                         FUN_00240c08(self->skelAnime, self->skelAnime->animation), 2, 0.0f);
        } else {
            self->timer = 240;
            self->actionFunc = FUN_0037837c;
            FUN_0046bf8c(self->skelAnime, (struct AnimationHeader*)2, 1.0f, 0.0f,
                         FUN_00240c08(self->skelAnime, (struct AnimationHeader*)2), 0, 5.0f);
        }
    }
}
}
