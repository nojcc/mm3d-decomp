/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Torch2/z_en_torch2.c.
 * EnTorch2_Update. `this` is `self`. The oc set is FUN_002130a4. EnTorch2_UpdateDeath fades alpha by 8
 * and then falls at gravity -1. */
#include "game/actors/En_Torch2/z_en_torch2.h"

extern "C" {

#ifdef NON_MATCHING
// 9 words off, same length. The decremented timer stays in r0 (the game moves it to r1), the cylinder call's
// arguments are scheduled differently, and the home rotation is stored after the state (the game stores it first, in
// r2).
void EnTorch2_Update(Actor* thisx, PlayState* play) {
    EnTorch2* self = (EnTorch2*)thisx;
    u16 targetAlpha;
    u16 remainingFrames;

    if (self->state == TORCH2_STATE_IDLE) {
        self->actor.update = EnTorch2_UpdateIdle;
        return;
    }

    self->actor.gravity = -1.0f;
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 20.0f, 70.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);

    if (self->framesUntilNextState == 0) {
        remainingFrames = 0;
    } else {
        remainingFrames = --self->framesUntilNextState;
    }

    if (remainingFrames == 0) {
        if (self->state == TORCH2_STATE_INITIALIZED) {
            if (self->alpha == 0) {
                Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
                self->actor.shape.rot.y = self->actor.home.rot.y;
                self->state = TORCH2_STATE_FADING_IN;
            }
            targetAlpha = 0;
        } else if (self->state == TORCH2_STATE_FADING_IN) {
            if ((self->actor.xzDistToPlayer > 32.0f) || (fabsf(self->actor.playerHeightRel) > 70.0f)) {
                self->state = TORCH2_STATE_SOLID;
            }
            targetAlpha = 60;
        } else {
            Collider_UpdateCylinder(&self->actor, &self->collider);
            FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
            targetAlpha = 255;
        }
        Math_StepToS(&self->alpha, targetAlpha, 8);
    }
}
#endif

void EnTorch2_UpdateDeath(Actor* thisx, PlayState* play) {
    EnTorch2* self = (EnTorch2*)thisx;

    if (Math_StepToS(&self->alpha, 0, 8)) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actor.gravity = -1.0f;
    Actor_MoveWithGravity(&self->actor);
}
}
