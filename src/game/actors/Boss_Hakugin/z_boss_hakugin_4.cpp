/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_Hakugin/z_boss_hakugin.c.
 * BossHakugin_UpdateDrawDmgEffect. `this` is `self`. MM3D's: fire and light orbs store the alpha, the scale and then
 * the type (from 0x4FE7E8 and 0x4FE8A4), where mm stores the type first; Actor_Spawn takes one more argument, 1. */
#include "game/actors/Boss_Hakugin/z_boss_hakugin.h"

extern "C" {

void BossHakugin_UpdateDrawDmgEffect(BossHakugin* self, PlayState* play, s32 colliderIndex) {
    if (self->actor.colChkInfo.damageEffect == GOHT_DMGEFF_FIRE) {
        self->drawDmgEffAlpha = 3.0f;
        self->drawDmgEffScale = 2.5f;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    } else if (self->actor.colChkInfo.damageEffect == GOHT_DMGEFF_LIGHT_ORB) {
        self->drawDmgEffAlpha = 3.0f;
        self->drawDmgEffScale = 2.5f;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_LIGHT_ORBS;
        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG,
                    self->bodyCollider.elements[colliderIndex].base.acDmgInfo.hitPos.x,
                    self->bodyCollider.elements[colliderIndex].base.acDmgInfo.hitPos.y,
                    self->bodyCollider.elements[colliderIndex].base.acDmgInfo.hitPos.z, 0, 0, 0,
                    CLEAR_TAG_PARAMS(CLEAR_TAG_LARGE_LIGHT_RAYS), 1);
    } else if (self->actor.colChkInfo.damageEffect == GOHT_DMGEFF_FREEZE) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        self->drawDmgEffScale = 2.5f;
        self->drawDmgEffFrozenSteamScale = 3.75f;
        self->drawDmgEffAlpha = 1.0f;
    } else if (self->actor.colChkInfo.damageEffect == GOHT_DMGEFF_BLUE_LIGHT_ORB) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_BLUE_LIGHT_ORBS;
        self->drawDmgEffScale = 2.5f;
        self->drawDmgEffAlpha = 3.0f;
        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG,
                    self->bodyCollider.elements[colliderIndex].base.acDmgInfo.hitPos.x,
                    self->bodyCollider.elements[colliderIndex].base.acDmgInfo.hitPos.y,
                    self->bodyCollider.elements[colliderIndex].base.acDmgInfo.hitPos.z, 0, 0, 3,
                    CLEAR_TAG_PARAMS(CLEAR_TAG_LARGE_LIGHT_RAYS), 1);
    }
}
}
