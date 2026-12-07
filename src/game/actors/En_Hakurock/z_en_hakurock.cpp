/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hakurock/z_en_hakurock.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the play argument MM3D's
 * EnHakurock_SpawnEffect also takes. EnHakurock_Stalactite_SetupStuckInGround is static: MM3D inlines it into
 * EnHakurock_Stalactite_Fall, which also breaks a stalactite that bounces off the player (MM3D only). MM3D sets the
 * stuck stalactite's timer after its position. */
#include "game/actors/En_Hakurock/z_en_hakurock.h"

extern "C" {

void EnHakurock_LargeStalactite_Wait(EnHakurock* self, PlayState* play) {
    if (EN_HAKUROCK_GET_TYPE(&self->actor) == EN_HAKUROCK_TYPE_NONE) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    }
}

static void EnHakurock_Stalactite_SetupStuckInGround(EnHakurock* self) {
    self->actor.params = EN_HAKUROCK_TYPE_STUCK_STALACTITE;
    self->actor.shape.shadowScale = 0.0f;
    self->actor.world.pos.y += 4.0f;
    self->timer = 15;
    self->actionFunc = EnHakurock_Stalactite_StuckInGround;
}

void EnHakurock_Stalactite_Fall(EnHakurock* self, PlayState* play) {
    if ((self->collider.base.ocFlags1 & OC1_HIT) && (self->collider.base.oc == self->actor.parent)) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_FALLING_STALACTITE_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_STUCK, play);
        Actor_PlaySfx(&self->actor, NA_SE_EV_OBJECT_STICK);
        EnHakurock_Stalactite_SetupStuckInGround(self);
    }

    Player* player = GET_PLAYER(play);

    if ((self->collider.base.ocFlags1 & OC1_HIT) && (self->collider.base.oc == &player->actor) &&
        (self->collider.base.atFlags & AT_BOUNCED)) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_FALLING_STALACTITE_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    }
}
}
