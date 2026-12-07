/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baguo/z_en_baguo.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Baguo/z_en_baguo.h"

extern "C" {

void EnBaguo_UndergroundIdle(EnBaguo* self, PlayState* play) {
    self->action = NEJIRON_ACTION_INACTIVE;
    if ((self->actor.xzDistToPlayer < 200.0f) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
        self->actor.draw = EnBaguo_DrawBody;
        Actor_PlaySfx(&self->actor, NA_SE_EN_BAKUO_APPEAR);
        self->actor.world.rot.z = 0;
        self->actor.world.rot.x = self->actor.world.rot.z;
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actionFunc = EnBaguo_EmergeFromUnderground;
    }
    self->actor.shape.rot.y = self->actor.world.rot.y;
}

// MM3D's turn of 0xE10 a frame and timer of 90 are mm's 0x1518 and 60 scaled for 30 frames a second.
void EnBaguo_EmergeFromUnderground(EnBaguo* self, PlayState* play) {
    self->actor.world.rot.y += 0xE10;
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if ((play->gameplayFrames % 8) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale - 20.0f, 10,
                                 8.0f, 500, 10, true);
    }
    Math_ApproachF(&self->actor.shape.shadowScale, 50.0f, 0.3f, 5.0f);
    Math_ApproachF(&self->actor.shape.yOffset, 2700.0f, 100.0f, 500.0f);
    if (self->actor.shape.yOffset > 2650.0f) {
        self->action = NEJIRON_ACTION_ACTIVE;
        self->actor.shape.yOffset = 2700.0f;
        self->timer = 90;
        self->actionFunc = EnBaguo_Idle;
    }
}

// MM3D's frame count: past 38 where mm has 26 and up.
void EnBaguo_PostDetonation(EnBaguo* self, PlayState* play) {
    if (self->timer == 0) {
        Actor_Kill(&self->actor);
    }
    if (self->timer > 38) {
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    }
}
}
