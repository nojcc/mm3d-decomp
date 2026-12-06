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
