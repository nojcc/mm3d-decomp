/* armcc 5.04 b82 matched TU. */
/* FUN_0056ec70 (0x56EC70): mm's EnFirefly_Perch: hangs, and dives when the player comes near. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_Firefly/z_en_firefly.h"

extern "C" {

void FUN_0056ec70(EnFirefly* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x100);
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->unk_810, 0x300);
    SkelAnime_Update(&self->skelAnime);
    if ((self->timer == 0) && (Rand_ZeroOne() < 0.02f)) {
        self->timer = 1;
    }
    if (self->actor.xzDistToPlayer < 120.0f) {
        FUN_004f7144(&self->skelAnime, 3.0f);
        self->actor.shape.rot.x = 0x1554;
        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        self->timer = 75;
        self->actor.speed = 2.0f;
        self->actionFunc = EnFirefly_DisturbDiveAttack;
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)0, -2.0f);
    }
}
}
