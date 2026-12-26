/* armcc 5.04 b82 matched TU. */
/* FUN_00455d68 (0x455D68): plays its animation, picks the next once it has ended, and runs its action. Written from the
 * game's code. */
#include "global.h"

struct Unk455D68;

typedef void (*Unk455D68Func)(Unk455D68* self, PlayState* play);

struct Unk455D68 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB4];
    /* 0x2AC */ SkelAnime skelAnime;
    /* 0x338 */ char unk_338[0x41C];
    /* 0x754 */ Unk455D68Func actionFunc;
};

extern "C" {

void FUN_00455d68(Unk455D68* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if ((s32)self->skelAnime.unk_3C.animation == 2) {
            FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)3, 1.0f, 0.0f,
                         FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)3), ANIMMODE_ONCE, -1.0f);
        } else {
            FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)2, 1.0f, 0.0f,
                         FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)2), ANIMMODE_LOOP, -1.0f);
        }
    }
    self->actionFunc(self, play);
}
}
