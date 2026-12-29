/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_004af9b8 (0x4AF9B8), an action the function at 0x3BEB18 sets: slows down, turns to the actor D_00679F78 and barks
 * on two frames of its animation. Written from the game's code. */
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game reaches D_00679F78 from 0x679F58, so its file has data before it (0x4AF9E4).
void FUN_004af9b8(EnInvadepoh* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    Math_SmoothStepToS(&self->actor.world.rot.y, Actor_WorldYawTowardActor(&self->actor, D_00679F78), 5, 0x1388, 100);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 15.0f, 0.0f, 5);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 3, 8000, 100);

    if (FUN_004cfac0(&self->skelAnime, 13.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 19.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_ANG_BARK);
    }

    if (self->unk_EA0) {
        FUN_004915bc(self);
    }
}
#endif
}
