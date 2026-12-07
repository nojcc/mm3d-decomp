/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnBbfall_SetupEmerge and
 * EnBbfall_EnableColliders are static: MM3D inlines them. EnBbfall_SetupEmerge sets the upward velocity right after the
 * gravity, where mm sets it after the collider flags. */
#include "game/actors/En_Bbfall/z_en_bbfall.h"

extern "C" {

static void EnBbfall_EnableColliders(EnBbfall* self) {
    self->collider.elements[0].base.atDmgInfo.effect = ELEM_MATERIAL_UNK1; // Fire
    self->collider.elements[1].base.atElemFlags |= ATELEM_ON;
    self->collider.elements[2].base.atElemFlags |= ATELEM_ON;
}

static void EnBbfall_SetupEmerge(EnBbfall* self) {
    self->actor.gravity = -1.0f;
    self->actor.velocity.y = 17.0f;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->collider.base.atFlags |= AT_ON;
    self->collider.base.acFlags |= AC_ON;
    self->collider.base.ocFlags1 |= OC1_ON;
    EnBbfall_EnableColliders(self);
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLEFALL_APPEAR);
    self->actionFunc = EnBbfall_Emerge;
}

void EnBbfall_WaitForPlayer(EnBbfall* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    } else if ((Player_GetMask(play) != PLAYER_MASK_STONE) && (self->actor.xyzDistToPlayerSq <= SQ(250.0f))) {
        EnBbfall_SetupEmerge(self);
    }
}
}
