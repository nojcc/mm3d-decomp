/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D plays the death animation by its index and sets a color filter of
 * its own (intensity 160 for 21 frames, where mm has 255 for 20). */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

void EnKame_SetupDead(EnKame* self, PlayState* play) {
    FUN_00512ba4(&self->snapperSkelAnime, ENKAME_ANIM_DEATH);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.atFlags &= ~AT_ON;
    self->collider.base.atFlags &= ~(AC_HARD | AC_HIT);
    self->actor.velocity.y = 15.0f;
    self->actor.speed = 1.5f;

    // This allows callers of this function to skip the "finishing blow" screen flash and game freeze as well
    // as the rotation that happens if the Snapper is killed by a projectile. Only EnKame_Stunned calls this
    // while passing NULL instead of play; in practice, this means that the only way to skip this code is to
    // kill the Snapper with an Ice Arrow, since that's the only attack that both stuns it and deals damage.
    if (play != NULL) {
        Enemy_StartFinishingBlow(play, &self->actor);
        if (self->actor.draw == EnKame_DrawSpikedSnapper) {
            self->actor.draw = EnKame_Draw;
        } else {
            func_800BE504(&self->actor, &self->collider);
        }
    }

    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_DEAD);
    self->timer = 0;
    self->actionFunc = EnKame_Dead;
}
}
