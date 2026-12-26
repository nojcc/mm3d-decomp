/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bb/z_en_bb.c.
 * EnBb_Damage in its own unit: z_en_bb.cpp has statics.
 * MM3D's: the damage and flying animations are updated here (mm's EnBb_Damage only decelerates),
 * EnBb_SetupDown is inlined, its flying loop is FUN_00512ba4 of index 0, and the down timer is 210
 * (mm's 140, scaled by 3 / 2). The stores follow the game: speed, then the timer, then gravity, then
 * the flame scales, then the AC flag. */
#include "game/actors/En_Bb/z_en_bb.h"

extern "C" {

void EnBb_Damage(EnBb* self, PlayState* play) {
    if (self->skelAnime.unk_3C.animation == BUBBLE_ANIM_DAMAGE) {
        if (FUN_004cfab0(&self->skelAnime)) {
            Animation_MorphToLoop(&self->skelAnime, BUBBLE_ANIM_FLYING, -2.0f);
        }
    } else if (self->skelAnime.unk_3C.animation == BUBBLE_ANIM_FLYING) {
        FUN_004cfab0(&self->skelAnime);
    }

    Math_SmoothStepToF(&self->actor.speed, 0.0f, 1.0f, 0.5f, 0.0f);
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && (self->actor.speed < 0.1f)) {
        FUN_00512ba4(&self->skelAnime, 0);
        self->collider.base.atFlags |= AT_ON;
        self->actor.speed = 2.0f;
        self->timer = 210;
        self->actor.gravity = -2.0f;
        self->flameScaleY = 0.0f;
        self->flameScaleX = 0.0f;
        self->collider.base.acFlags |= AC_ON;
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_DOWN);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->actionFunc = EnBb_Down;
    }
}
}
