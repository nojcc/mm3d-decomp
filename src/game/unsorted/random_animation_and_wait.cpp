/* armcc 5.04 b82 matched TU. */
/* FUN_003794b0 (0x3794B0): plays one of three animations at random and waits for a random time. Written from the game's
 * code. */
#include "global.h"

typedef void (*Unk3794B0Func)(Unk3794B0* self, PlayState* play);

struct Unk3794B0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk3794B0Func actionFunc;
    /* 0x1FC */ char unk_1FC[6];
    /* 0x202 */ u8 animIndex;
    /* 0x203 */ char pp;
    /* 0x204 */ s16 timer;
    /* 0x206 */ char unk_206[0x42];
    /* 0x248 */ SkelAnime skelAnime;
}; // size = 0x2D4

extern "C" {

void FUN_003794b0(Unk3794B0* self) {
    self->actionFunc = FUN_0026fa2c;
    self->animIndex = Rand_ZeroFloat(2.999f);
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)D_006600A2[self->animIndex], -10.0f);
    self->actor.flags |= 1;
    self->timer = (Rand_ZeroFloat(50.0f) + 50.0f) * 3.0f * 0.5f + 0.5f;
}
}
