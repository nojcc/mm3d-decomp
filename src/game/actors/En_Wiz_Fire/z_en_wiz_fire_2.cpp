/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz_Fire/z_en_wiz_fire.c.
 * EnWiz_SmallFlame, in its own unit so the setup in the other unit stays as it matched.
 * `this` is `self`.
 * MM3D's: the timer test is 15, the fading flame does not approach its scale, the ice sound's radius
 * is 75, and both sounds already include SFX_FLAG. */
#include "game/actors/En_Wiz_Fire/z_en_wiz_fire.h"

extern "C" {

void EnWiz_SmallFlame(EnWizFire* self, PlayState* play) {
    if (self->timer > 15) {
        Math_ApproachF(&self->scale, self->targetScale, 0.3f, 0.01f);
    } else {
        Math_ApproachZeroF(&self->alpha, 1.0f, 35.0f);
        if ((self->timer == 0) && (self->alpha < 2.0f)) {
            Actor_Kill(&self->actor);
        }
        return;
    }
    if (self->collider.base.acFlags & AC_HIT) {
        if (self->timer != 0) {
            self->collider.base.acFlags &= ~AC_HIT;
            if (self->timer > 15) {
                self->timer -= 15;
            }
            if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags == 0x1000) {
                self->timer = 0;
                self->hitByIceArrow = true;
                SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 75, NA_SE_EV_ICE_MELT);
            }
        }
    }
    if (self->timer != 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BURN_OUT);
    }
}
}
