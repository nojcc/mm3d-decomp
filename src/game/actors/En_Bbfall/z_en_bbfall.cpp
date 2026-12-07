/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnBbfall_SetupEmerge and
 * EnBbfall_EnableColliders are static: MM3D inlines them. EnBbfall_SetupEmerge sets the upward velocity right after the
 * gravity, where mm sets it after the collider flags. EnBbfall_PlaySfx and EnBbfall_SetupFly are static too (MM3D
 * inlines them), and EnBbfall_PlaySfx's Animation_OnFrame is FUN_004cfac0(skel, frame, 2/3). EnBbfall_SinkIntoLava
 * sets the timer to 15 where mm's is 10 (20 fps to 30 fps) and calls EnBbfall_SetupWaitForPlayer out of line. */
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

static void EnBbfall_PlaySfx(EnBbfall* self) {
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_MOUTH);
    }

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_BUBLEFALL_FIRE);
}

#ifdef NON_MATCHING
// 11 words off.
static void EnBbfall_SetupFly(EnBbfall* self) {
    self->flameOpacity = 255;
    self->isBgCheckCollisionEnabled = true;
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.speed = 5.0f;
    self->actor.gravity = -1.0f;
    self->actionFunc = EnBbfall_Fly;
}

void EnBbfall_Emerge(EnBbfall* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (self->actor.home.pos.y < self->actor.world.pos.y) {
        EnBbfall_SetupFly(self);
    }

    EnBbfall_PlaySfx(self);
}
#endif

void EnBbfall_SinkIntoLava(EnBbfall* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (self->actor.world.pos.y < (self->actor.floorHeight - 90.0f)) {
        self->timer = 15;
        EnBbfall_SetupWaitForPlayer(self);
    } else {
        EnBbfall_PlaySfx(self);
    }
}
}
