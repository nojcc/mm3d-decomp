/* armcc 5.04 b82 matched TU. */
/* FUN_00379a28 (0x379A28): has the actor fly at the player for 8 frames. Written from the game's code. */
#include "global.h"

typedef void (*Unk379A28Func)(Unk379A28* self, PlayState* play);

struct Unk379A28 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ Unk379A28Func actionFunc;
    /* 0x288 */ u8 unk_288;
    /* 0x289 */ char unk_289[4];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ s16 unk_28E;
    /* 0x290 */ char unk_290[0x851];
    /* 0xAE1 */ u8 unk_AE1;
    /* 0xAE2 */ char unk_AE2[2];
    /* 0xAE4 */ u8 unk_AE4;
}; // size = 0xAE8

extern "C" {

void FUN_00379a28(Unk379A28* self) {
    self->actor.speed = 5.0f;
    if (self->unk_288 == 0) {
        self->unk_AE4 = 9;
        self->unk_AE1 |= 4;
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)0, -5.0f);
    }
    self->unk_28E = 8;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->unk_28D |= 8;
    self->actionFunc = FUN_00275684;
}
}
