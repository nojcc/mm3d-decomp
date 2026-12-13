/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Icicle/z_bg_icicle.c.
 * BgIcicle_Fall in its own unit: z_bg_icicle.cpp has statics.
 * MM3D's: DynaPoly_EnableCollision is FUN_004e9810. */
#include "game/actors/Bg_Icicle/z_bg_icicle.h"

extern "C" {

void BgIcicle_Fall(BgIcicle* self, PlayState* play) {
    if ((self->collider.base.atFlags & AT_HIT) || (self->dyna.actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->collider.base.atFlags &= ~AT_HIT;
        self->dyna.actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;

        if (self->dyna.actor.world.pos.y < self->dyna.actor.floorHeight) {
            self->dyna.actor.world.pos.y = self->dyna.actor.floorHeight;
        }

        BgIcicle_Break(self, play, 40.0f);

        if (self->dyna.actor.params == ICICLE_STALACTITE_REGROW) {
            self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 120.0f;
            FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
            self->actionFunc = BgIcicle_Regrow;
        } else {
            Actor_Kill(&self->dyna.actor);
        }
    } else {
        Actor_MoveWithGravity(&self->dyna.actor);
        self->dyna.actor.world.pos.y += 40.0f;
        Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
        self->dyna.actor.world.pos.y -= 40.0f;
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    }
}
}
