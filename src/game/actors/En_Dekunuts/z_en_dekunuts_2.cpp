/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * func_808BE6C4 in its own unit: it inlines func_808BDC9C, which z_en_dekunuts.cpp already inlines into matched
 * functions. The skeleton update is FUN_004cfab0. */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

static void func_808BDC9C(EnDekunuts* self) {
    FUN_00515538(&self->skelAnime, DEKU_SCRUB_ANIM_BURROW, -5.0f);
    self->unk_190 = 0;
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
    self->actionFunc = func_808BDD54;
}

void func_808BE6C4(EnDekunuts* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Player_GetMask(play) != PLAYER_MASK_STONE) {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);
    }
    if (self->actor.xzDistToPlayer > 480.0f) {
        func_808BDC9C(self);
    }
}
}
