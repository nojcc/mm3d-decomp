/* armcc 5.04 b82 matched TU. */
/* FUN_0037ca7c (0x37CA7C): has the actor run away from the player for 150 frames. Written from the game's code. */
#include "global.h"

typedef void (*Unk37CA7CFunc)(Unk37CA7C* self, PlayState* play);

struct Unk37CA7C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ Unk37CA7CFunc actionFunc;
    /* 0x288 */ char unk_288[0x892];
    /* 0xB1A */ s16 unk_B1A;
    /* 0xB1C */ char unk_B1C[2];
    /* 0xB1E */ s16 unk_B1E;
    /* 0xB20 */ char unk_B20[0x14];
    /* 0xB34 */ s16 unk_B34;
}; // size = 0xB38

static inline void EnSkel_SetUnk89(SkelAnime* skelAnime, u8 value) {
    skelAnime->unk_89 = value;
}

extern "C" {

void FUN_0037ca7c(Unk37CA7C* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)13, -2.0f);
    EnSkel_SetUnk89(&self->skelAnime, 0);
    self->actor.speed = 8.0f;
    self->unk_B1E = 150;
    self->actor.world.rot.y = self->unk_B34;
    self->unk_B1A = self->actor.yawTowardsPlayer + 0x8000;
    self->actionFunc = FUN_0027b74c;
}
}
