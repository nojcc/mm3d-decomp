/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Icicle/z_bg_icicle.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. BgIcicle_UpdateAttacked is
 * static and inlined into BgIcicle_Update; BgIcicle_Break stays out of line.
 */
#include "game/actors/Bg_Icicle/z_bg_icicle.h"

extern "C" {

#ifdef NON_MATCHING
static void BgIcicle_UpdateAttacked(BgIcicle* self, PlayState* play) {
    s32 dropItem00Id;

    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;

        if (self->dyna.actor.params == ICICLE_STALAGMITE_RANDOM_DROP) {
            BgIcicle_Break(self, play, 50.0f);

            if (self->unk_160 != 0xFF) {
                Item_DropCollectibleRandom(play, NULL, &self->dyna.actor.world.pos, self->unk_160 << 4);
            }
        } else if (self->dyna.actor.params == ICICLE_STALAGMITE_FIXED_DROP) {
            dropItem00Id = func_800A8150(self->unk_160);
            BgIcicle_Break(self, play, 50.0f);
            Item_DropCollectible(play, &self->dyna.actor.world.pos, (self->unk_161 << 8) | dropItem00Id);
        } else {
            if (self->dyna.actor.params == ICICLE_STALACTITE_REGROW) {
                BgIcicle_Break(self, play, 40.0f);
                self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 120.0f;
                FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
                self->actionFunc = BgIcicle_Regrow;
                return;
            }

            BgIcicle_Break(self, play, 40.0f);
        }

        Actor_Kill(&self->dyna.actor);
    }
}

// 2 words off: before the tail call to CollisionCheck_SetAC the game pops d8 and then sets r0 to play; armcc sets
// r0 first. Dropping the pad and passing thisx to Collider_UpdateCylinder tried.
void BgIcicle_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    BgIcicle* self = (BgIcicle*)thisx;

    BgIcicle_UpdateAttacked(self, play);
    self->actionFunc(self, play);

    if (self->actionFunc != BgIcicle_Regrow) {
        Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

} // extern "C"
