/* armcc 5.04 b82 matched TU. */
/* FUN_0037ca7c (0x37CA7C): has the actor run away from the player for 150 frames. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

void FUN_0037ca7c(EnBigslime* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)13, -2.0f);
    SkelAnime_SetUnk89(&self->skelAnime, 0);
    self->actor.speed = 8.0f;
    self->jumpTimer = 150;
    self->actor.world.rot.y = self->gekkoRot.y;
    self->gekkoYaw = self->actor.yawTowardsPlayer + 0x8000;
    self->actionFunc = FUN_0027b74c;
}
}
