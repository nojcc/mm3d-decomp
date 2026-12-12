/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dg/z_en_dg.c.
 * EnDg_BackAwayFromGoron in its own unit: EnDg_PlaySfxGrowl is static in z_en_dg.cpp, so this unit has its
 * own copy. The wait is 75 frames, mm's 50 times 1.5. The growl is tested on frame 0. */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

static void EnDg_PlaySfxGrowl(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_GROAN);
    }
}

void EnDg_BackAwayFromGoron(EnDg* self, PlayState* play) {
    self->actor.velocity.y = 0.0f;
    self->actor.gravity = -3.0f;

    if (DECR(self->timer) == 0) {
        self->timer = 75;
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_RUN);
        self->actionFunc = EnDg_RunAwayFromGoron;
    } else {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 4, 0x3E8, 1);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            self->actor.shape.rot.y = self->actor.wallYaw;
        }

        self->actor.world.rot.y = self->actor.shape.rot.y;
        Math_ApproachF(&self->actor.speed, -1.5f, 0.2f, 1.0f);
        Actor_MoveWithGravity(&self->actor);
    }

    EnDg_PlaySfxWalk(self);
    EnDg_PlaySfxGrowl(self, 0.0f);
}
}
