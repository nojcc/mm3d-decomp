/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Karebaba/z_en_karebaba.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnKarebaba_ResetColliders and EnKarebaba_SetupDead are static: MM3D
 * inlines them into EnKarebaba_DeadItemDrop. EnKarebaba_SetupDead's 300 is mm's 200 scaled for 30 frames a second, and
 * EnKarebaba_Regrow grows over 30 frames, mm's 20. */
#include "game/actors/En_Karebaba/z_en_karebaba.h"

extern "C" {

static void EnKarebaba_ResetColliders(EnKarebaba* self) {
    self->hurtCollider.dim.radius = 7;
    self->hurtCollider.dim.height = 25;
    self->hurtCollider.base.colMaterial = COL_MATERIAL_HARD;
    self->hurtCollider.base.acFlags |= AC_HARD;
    self->attackCollider.dim.height = 25;
}

static void EnKarebaba_SetupDead(EnKarebaba* self) {
    FUN_0048e844(&self->skelAnime, &gDekuBabaFastChompAnim, 0.0f, 0.0f, 0.0f, ANIMMODE_ONCE, 0.0f);
    EnKarebaba_ResetColliders(self);
    self->actor.shape.rot.x = -0x4000;
    self->timer = 300;
    self->actor.parent = NULL;
    self->actor.shape.shadowScale = 0.0f;
    self->drawDmgEffAlpha = 0.0f;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actionFunc = EnKarebaba_Dead;
}

void EnKarebaba_DeadItemDrop(EnKarebaba* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }

    if (Actor_HasParent(&self->actor, play) || (self->timer == 0)) {
        EnKarebaba_SetupDead(self);
    } else {
        Actor_OfferGetItemNearby(&self->actor, play, GI_DEKU_STICKS_1);
    }
}
void EnKarebaba_Regrow(EnKarebaba* self, PlayState* play) {
    f32 scale;

    self->timer++;
    scale = self->timer * (1.0f / 30.0f);
    Actor_SetScale(&self->actor, 0.005f * scale);
    self->actor.world.pos.y = self->actor.home.pos.y + (14.0f * scale);

    if (self->timer == 30) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        if (self->actor.params == ENKAREBABA_1) {
            Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_ENEMY);
        }
        EnKarebaba_SetupIdle(self);
    }
}
}
