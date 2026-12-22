/* armcc 5.04 b82 matched TU. */
/* FUN_0030cbf8 (0x30CBF8): has the actor walk where it faces with its animation 10. Written from the game's code. */
#include "global.h"

typedef void (*Unk30CBF8Func)(Unk30CBF8* self, PlayState* play);

struct Unk30CBF8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xBF4];
    /* 0xE78 */ Unk30CBF8Func actionFunc;
    /* 0xE7C */ char unk_E7C[8];
    /* 0xE84 */ u8 unk_E84;
}; // size = 0xE88

extern "C" {

void FUN_0030cbf8(Unk30CBF8* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)10, -4.0f);
    self->actor.speed = 0.9f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = FUN_0057389c;
    self->unk_E84 = 0;
}
}
