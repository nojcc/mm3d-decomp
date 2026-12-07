/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Okuta/z_en_okuta.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnOkuta_Thaw and EnOkuta_SetupDamaged are static: MM3D inlines them
 * into EnOkuta_Frozen. EnOkuta_SetupDamaged's color filter is MM3D's own (intensity 160 for 21 frames, where mm has 255
 * for 11). */
#include "game/actors/En_Okuta/z_en_okuta.h"

extern "C" {

static void EnOkuta_Thaw(EnOkuta* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_OKUTA_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->collider.base.colMaterial = COL_MATERIAL_HIT0;
    }
}

static void EnOkuta_SetupDamaged(EnOkuta* self) {
    Animation_MorphToPlayOnce(&self->skelAnime, &gOctorokHitAnim, -5.0f);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->collider.base.acFlags &= ~AC_ON;
    Actor_SetScale(&self->actor, 0.01f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_DEAD1);
    self->actionFunc = EnOkuta_Damaged;
}

void EnOkuta_Frozen(EnOkuta* self, PlayState* play) {
    DECR(self->timer);

    if (self->timer == 0) {
        EnOkuta_Thaw(self, play);
        EnOkuta_SetupDamaged(self);
    }
}
}
