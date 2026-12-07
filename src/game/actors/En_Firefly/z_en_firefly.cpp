/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Firefly/z_en_firefly.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * EnFirefly_SetupFlyAway, static because MM3D inlines it: it flies away for 225 frames (mm's 150) and morphs to its
 * first animation, which mm's does not. */
#include "game/actors/En_Firefly/z_en_firefly.h"

extern "C" {

#ifdef NON_MATCHING
// 1 word short: the game stores the play speed through &skelAnime (add, vstr) where this stores it at its offset in
// the actor, as in func_80B2D140 (EnPoh); everything after is a word early.
static void EnFirefly_SetupFlyAway(EnFirefly* self) {
    self->timer = 225;
    self->pitchTarget = 0x954;
    self->skelAnime.playSpeed = 1.0f;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)0, -2.0f);
    self->actionFunc = EnFirefly_FlyAway;
}

void EnFirefly_Rebound(EnFirefly* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x100);
    Math_StepToF(&self->actor.velocity.y, 0.0f, 0.4f);
    if (Math_StepToF(&self->actor.speed, 0.0f, 0.15f)) {
        if (self->timer != 0) {
            self->timer--;
        }

        if (self->timer == 0) {
            EnFirefly_SetupFlyAway(self);
        }
    }
}
#endif
}
