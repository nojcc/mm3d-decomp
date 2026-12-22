/* armcc 5.04 b82 matched TU. */
/* FUN_002c315c (0x2C315C): has the actor float where it is for a while. Written from the game's code. */
#include "global.h"

typedef void (*Unk2C315CFunc)(Unk2C315C* self, PlayState* play);
struct Unk2C315C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ Unk2C315CFunc actionFunc;
    /* 0x288 */ char unk_288[5];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ s16 unk_28E;
}; // size = 0x290

extern "C" {

void FUN_002c315c(Unk2C315C* self) {
    if (self->actionFunc != FUN_0024f320) {
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)4, -3.0f);
    }
    self->unk_28E = FUN_001f7488(15, 3);
    self->unk_28D |= 7;
    self->actionFunc = FUN_0053c7f8;
}
}
