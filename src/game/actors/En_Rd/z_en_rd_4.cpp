/* armcc 5.04 b82 matched TU. */
/* FUN_0045da5c (0x45DA5C): starts its animation 16 and EnRd_Pirouette, for 7 to 23 frames. FUN_0045dc20 (0x45DC20):
 * starts its animation 17 and FUN_003656d0, for 7 to 23 frames. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Rd/z_en_rd.h"

extern "C" {

static inline void SetUnk89(SkelAnime* skelAnime, u8 value) {
    skelAnime->unk_89 = value;
}

void FUN_0045da5c(EnRd* self) {
    SetUnk89(&self->skelAnime, 1);
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)16, 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)16), 0, -6.0f);
    self->action = 16;
    self->animationJudderTimer = (Rand_ZeroOne() * 10.0f + 5.0f) * 3.0f * 0.5f + 0.5f;
    self->actor.speed = 0.0f;
    self->actionFunc = EnRd_Pirouette;
}

void FUN_0045dc20(EnRd* self) {
    SetUnk89(&self->skelAnime, 1);
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)17, 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)17), 0, -6.0f);
    self->action = 15;
    self->animationJudderTimer = (Rand_ZeroOne() * 10.0f + 5.0f) * 3.0f * 0.5f + 0.5f;
    self->actor.speed = 0.0f;
    self->pirouetteAngularVelocity = 0;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = FUN_003656d0;
}
}
