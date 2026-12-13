/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rat/z_en_rat.c.
 * EnRat_SpottedPlayer, in its own unit so the one-caller statics in z_en_rat.cpp stay inlined.
 * MM3D's: the frame tests are FUN_0022dc60 of the frame at 2/3. The chase setup and the spark
 * offsets are inlined here. The run speed is 6.1 scaled by 2/3, and the run animation is index 1. */
#include "game/actors/En_Rat/z_en_rat.h"

extern "C" {

static void EnRat_UpdateSparkOffsets(EnRat* self) {
    s32 i;
    Vec3f* ptr;

    for (i = 0; i < ARRAY_COUNT(self->sparkOffsets); i++) {
        ptr = &self->sparkOffsets[i];
        ptr->x = Rand_CenteredFloat(6.0f);
        ptr->y = Rand_CenteredFloat(6.0f);
        ptr->z = Rand_CenteredFloat(6.0f);
    }
}

static void EnRat_SetupChasePlayer(EnRat* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)EN_RAT_ANIM_RUN, -5.0f);
    self->actor.speed = 6.1f * 2.0f / 3.0f;
    EnRat_UpdateSparkOffsets(self);
    self->actionFunc = EnRat_ChasePlayer;
}

void EnRat_SpottedPlayer(EnRat* self, PlayState* play) {
    if ((self->animLoopCounter == 3) && FUN_0022dc60(&self->skelAnime, 5.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BOMCHU_AIM);
    }

    if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3.0f)) {
        self->animLoopCounter--;
        if (self->animLoopCounter == 0) {
            EnRat_SetupChasePlayer(self);
        }
    }
}
}
