/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sb/z_en_sb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the animations
 * are indices (SB_ANIM_*) and Animation_GetLastFrame takes the skeleton (FUN_00240c08), and the Animation_Change
 * calls (FUN_0046bf8c) in EnSb_SetupOpen and EnSb_SetupBounce pass morphFrames -0.0f (mm's 0.0f). EnSb_SetupOpen and
 * EnSb_SetupBounce are static (MM3D inlines them). */
#include "game/actors/En_Sb/z_en_sb.h"

extern "C" {

static void EnSb_SetupOpen(EnSb* self) {
    FUN_0046bf8c(&self->skelAnime, SB_ANIM_OPEN, 1.0f, 0, FUN_00240c08(&self->skelAnime, SB_ANIM_OPEN), ANIMMODE_ONCE,
                 -0.0f);
    self->state = SHELLBLADE_OPEN;
    self->actionFunc = EnSb_Open;
    //! @bug Incorrect sfx (mm's note): OoT's NA_SE_EN_SHELL_MOUTH, which is NA_SE_EN_KUSAMUSHI_VIBE in MM
    Actor_PlaySfx(&self->actor, NA_SE_EN_KUSAMUSHI_VIBE);
}

static void EnSb_SetupBounce(EnSb* self) {
    FUN_0046bf8c(&self->skelAnime, SB_ANIM_BOUNCE, 1.0f, 0, FUN_00240c08(&self->skelAnime, SB_ANIM_BOUNCE),
                 ANIMMODE_ONCE, -0.0f);
    self->state = SHELLBLADE_BOUNCE;
    self->actionFunc = EnSb_Bounce;
}

void EnSb_Idle(EnSb* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x7D0, 0);
    if ((self->actor.xzDistToPlayer <= 240.0f) && (self->actor.xzDistToPlayer > 0.0f)) {
        EnSb_SetupOpen(self);
    }
}

void EnSb_Lunge(EnSb* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.2f);
    if ((self->actor.velocity.y <= -0.1f) || (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH)) {
        if (!(self->actor.depthInWater > 0.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
        }
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND_TOUCH;
        EnSb_SetupBounce(self);
    }
}
}
