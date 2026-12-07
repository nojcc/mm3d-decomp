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

void EnOkuta_SetupFloat(EnOkuta* self) {
    Animation_PlayLoop(&self->skelAnime, &gOctorokFloatAnim);

    // `EnOkuta_Float` uses `timer` to track how many times the float animation loops before shooting at the player.
    if (self->actionFunc == EnOkuta_Shoot) {
        self->timer = 12;
    } else {
        self->timer = 0;
    }

    self->actionFunc = EnOkuta_Float;
}

static f32 EnOkuta_GetFloatHeight(EnOkuta* self) {
    f32 height = self->actor.world.pos.y + self->actor.playerHeightRel + 60.0f;

    // `EnOkuta_Init` sets the Octorok's home y-position to be the water's surface, so this ensures that the Octorok
    // will always be either at the water's surface or below it.
    if (self->actor.home.pos.y < height) {
        return self->actor.home.pos.y;
    }

    return height;
}

static void EnOkuta_SetupHide(EnOkuta* self) {
    Animation_PlayOnce(&self->skelAnime, &gOctorokHideAnim);
    self->actionFunc = EnOkuta_Hide;
}

void EnOkuta_Float(EnOkuta* self, PlayState* play) {
    if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
        self->actor.world.pos.y = self->actor.home.pos.y;
    } else {
        self->actor.world.pos.y = EnOkuta_GetFloatHeight(self);
    }

    FUN_004cfab0(&self->skelAnime);

    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        DECR(self->timer);
    }

    if (FUN_004cfac0(&self->skelAnime, 0.5f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_COMMON_WATER_SLW);
    }

    if ((self->actor.xzDistToPlayer > 560.0f) ||
        ((self->actor.xzDistToPlayer < 160.0f) && (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK))) {
        EnOkuta_SetupHide(self);
    } else {
        s16 yawDiff = Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0xE38, 0x38E);

        if ((ABS_ALT(yawDiff) < 0x38E) && ((((EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK)) &&
                                            (self->timer == 0) && (self->actor.playerHeightRel < 120.0f)) ||
                                           ((EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_BLUE_OCTOROK) &&
                                            ((self->timer == 0) || (self->actor.xzDistToPlayer < 150.0f))))) {
            EnOkuta_SetupShoot(self, play);
        }
    }
}
}
