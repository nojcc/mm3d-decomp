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

static void EnOkuta_SpawnSplash(EnOkuta* self, PlayState* play) {
    EffectSsGSplash_Spawn(play, &self->actor.home.pos, NULL, NULL, 0, 1300);
}

#ifdef NON_MATCHING
// 17 words off: MM3D keeps 30.0f in s17 and moves it to s16 for the bubbles, keeps self in r4 through the bubble loop
// and multiplies the scale by 0.5f and 0.01f apart; here self is copied to r6 and the two constants swap registers.
static void EnOkuta_SpawnBubbles(EnOkuta* self, PlayState* play) {
    s32 i;

    for (i = 0; i < 10; i++) {
        EffectSsBubble_Spawn(play, &self->actor.world.pos, -10.0f, 10.0f, 30.0f, 0.25f);
    }
}

void EnOkuta_Hide(EnOkuta* self, PlayState* play) {
    Math_ApproachF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.5f, 30.0f);

    if (FUN_004cfab0(&self->skelAnime)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_COMMON_WATER_MID);
        EnOkuta_SpawnBubbles(self, play);
        EnOkuta_SetupWaitToAppear(self);
    } else {
        f32 curFrame = FUN_004ab850(&self->skelAnime);

        if (curFrame >= 4.0f) {
            f32 scale = (6.0f - curFrame) * 0.5f;

            Actor_SetScale(&self->actor, scale * 0.01f);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_SINK);
    }

    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        EnOkuta_SpawnSplash(self, play);
    }
}
#endif

void EnOkuta_FrozenInIceBlock(EnOkuta* self, PlayState* play) {
    self->actor.colorFilterTimer = 15;

    if ((self->actor.child == NULL) || (self->actor.child->update == NULL)) {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;

        if (Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 10.0f)) {
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            EnOkuta_SetupFloat(self);
        }
    }
}

static void EnOkuta_SetupDie(EnOkuta* self) {
    Animation_MorphToPlayOnce(&self->skelAnime, &gOctorokDieAnim, -3.0f);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->timer = 0;
    self->actionFunc = EnOkuta_Die;
}

void EnOkuta_Damaged(EnOkuta* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health == 0) {
            EnOkuta_SetupDie(self);
        } else {
            self->collider.base.acFlags |= AC_ON;
            EnOkuta_SetupFloat(self);
        }
    }

    Math_ApproachF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.5f, 5.0f);
}

void EnOkuta_Appear(EnOkuta* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if ((self->actor.xzDistToPlayer < 160.0f) && (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK)) {
            EnOkuta_SetupHide(self);
        } else {
            EnOkuta_SetupFloat(self);
        }
    } else {
        f32 curFrame = FUN_004ab850(&self->skelAnime);

        if (curFrame <= 4.0f) {
            Actor_SetScale(&self->actor, curFrame * 0.25f * 0.01f);
        } else if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
            Actor_SetScale(&self->actor, 0.01f);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_JUMP);
    }

    if (FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
    }

    if ((FUN_004cfac0(&self->skelAnime, 3.0f, 2.0f / 3)) || (FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3))) {
        EnOkuta_SpawnSplash(self, play);
    }
}
#ifdef NON_MATCHING
// 13 words off: MM3D reads the hit animation's handle for its last frame from the unit's handle table base (0x67F940
// + 24) and keeps a second literal for its address, where the extern handle shares one literal; the literals after it
// shift by a word.
void EnOkuta_Spin(EnOkuta* self, PlayState* play) {
    self->timer--;
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x400);

    if (FUN_004cfab0(&self->skelAnime)) {
        FUN_0048e844(&self->skelAnime, &gOctorokHitAnim, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, gOctorokHitAnim) - 3.0f, ANIMMODE_ONCE, -3.0f);
    }

    if (self->timer < 15) {
        self->actor.shape.rot.y += (s16)(Math_SinF(self->timer * (M_PIf / 30.0f)) * 2.0f / 3.0f * 0x2000);
    } else {
        self->actor.shape.rot.y += 0x2000 * 2.0f / 3.0f;
    }

    if (self->timer == 0) {
        EnOkuta_SetupFloat(self);
    }
}
#endif
}
