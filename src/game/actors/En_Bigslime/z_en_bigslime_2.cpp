/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.c.
 * EnBigslime_StunGekko, with EnBigslime_GekkoThaw and EnBigslime_SetupDamageGekko inlined. */
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

#ifdef NON_MATCHING
// About 10 words off: the game loads the 0 for unk_89 again (0x565D1C).
static void EnBigslime_GekkoSfxOutsideBigslime(EnBigslime* self, u32 sfxId) {
    Audio_PlaySfx_AtPos(&self->gekkoProjectedPos, sfxId);
}

static void EnBigslime_GekkoThaw(EnBigslime* self, PlayState* play) {
    if (self->gekkoDrawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->gekkoDrawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->gekkoCollider.base.colMaterial = COL_MATERIAL_HIT6;
        self->gekkoCollider.elem.elemMaterial = ELEM_MATERIAL_UNK1;
        self->gekkoDrawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->gekkoBodyPartsPos, GEKKO_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR;
    }
}

static void EnBigslime_SetupDamageGekko(EnBigslime* self, s32 isNotFrozen) {
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)9, -3.0f);
    self->skelAnime.unk_89 = 0;
    self->gekkoCollider.base.acFlags &= ~AC_ON;
    self->damageSpinTimer = 30;
    self->actor.speed = 10.0f;
    self->actor.gravity = -2.0f;
    self->actor.velocity.y = 0.0f;
    if (isNotFrozen) {
        func_800BE504(&self->actor, &self->gekkoCollider);
    }

    EnBigslime_GekkoSfxOutsideBigslime(self, NA_SE_EN_FROG_DAMAGE);
    if (CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED)) {
        self->actor.flags &= ~ACTOR_FLAG_HOOKSHOT_ATTACHED;
    }

    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->actionFunc = EnBigslime_DamageGekko;
}

void EnBigslime_StunGekko(EnBigslime* self, PlayState* play) {
    self->stunTimer--;
    if (self->stunTimer == 0) {
        if (self->gekkoDrawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
            EnBigslime_GekkoThaw(self, play);
            EnBigslime_SetupDamageGekko(self, false);
        } else {
            self->gekkoCollider.base.acFlags &= ~AC_ON;
            FUN_004ae710(self);
        }
    }
}
#endif
}
