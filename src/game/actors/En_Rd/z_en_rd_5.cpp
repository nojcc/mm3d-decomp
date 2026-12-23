/* armcc 5.04 b82 matched TU. */
/* FUN_004a45c0 (0x4A45C0): starts its squatting dance. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Rd/z_en_rd.h"

extern "C" {

static inline void SkelAnime_SetUnk89(SkelAnime* skelAnime, u8 value) {
    skelAnime->unk_89 = value;
}
void FUN_004a45c0(EnRd* self) {
    SkelAnime_SetUnk89(&self->skelAnime, 1);
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)18, 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)18), 0, -6.0f);
    self->action = 14;
    self->animationJudderTimer = (Rand_ZeroOne() * 10.0f + 5.0f) * 3.0f * 0.5f + 0.5f;
    self->actor.speed = 0.0f;
    self->danceEndTimer = 0;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = FUN_003d49ac;
}
}
