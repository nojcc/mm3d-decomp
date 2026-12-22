/* armcc 5.04 b82 matched TU. */
/* FUN_00380d54 (0x380D54): stops for a random time with its animation 8 and a sound. Written from the game's code. */
#include "global.h"

struct Unk281C84;
typedef void (*Unk281C84Func)(Unk281C84* self, PlayState* play);

struct Unk281C84 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1A];
    /* 0x212 */ s16 timer;
    /* 0x214 */ char unk_214[0xC];
    /* 0x220 */ Unk281C84Func actionFunc;
    /* 0x224 */ char unk_224[0x5FC];
    /* 0x820 */ SkelAnime skelAnime;
}; // size = 0x8AC

extern "C" {

void FUN_00380d54(Unk281C84* self) {
    self->actionFunc = FUN_00281d48;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)8, -10.0f);
    self->timer = (s16)(Rand_ZeroFloat(25.0f) + 25.0f) * 3.0f * 0.5f + 0.5f;
    Actor_PlaySfx(&self->actor, 0x10004C8);
}
}
